// Slim stoken (1.15.1): externe invoer (prijzen, netvermogen, kamertemperaturen via MQTT) en een prijsplan voor 24 uur.
// De oude blokstook/zonneboost/dynamisch tarief via het kamersetpoint is verwijderd (te veel EEPROM-schrijfacties).
// Sturen gebeurt nu alleen met pauzes via de par. 36-timer in het werkgeheugen (pause.cpp): geen slijtage.
#include "loribus.h"
#include <ArduinoJson.h>
#include <time.h>

BsInfo bsInfo;
std::atomic<bool> bsPlanChanged{false};
static uint32_t lastStepMs = 0, lastPlanMs = 0, statsYmd = 0, planSig = 0;
static float tAvgOwn = NAN;           // eigen gemiddelde buitentemperatuur (reserve voor C4 4D 25)
static std::atomic<uint32_t> roomMinBits{0}, roomMaxBits{0}, netBits{0};
static std::atomic<uint32_t> roomMinAt{0}, roomMaxAt{0}, netAt{0};
static constexpr uint32_t ROOM_FRESH_MS = 30UL * 60 * 1000, NET_FRESH_MS = 120000;

// uurprijzen (epoch van het begin van het uur, €/kWh), oplopend gesorteerd
struct PriceSlot { uint32_t h; float p; };
static constexpr int MAXP = 72;
static PriceSlot prices[MAXP];
static int nPrices = 0;
static PriceSlot staged[MAXP];
static int nStaged = 0;
static std::atomic<bool> stagedReady{false};
static portMUX_TYPE priceMux = portMUX_INITIALIZER_UNLOCKED;

static float bitsF(uint32_t b) { float f; memcpy(&f, &b, 4); return f; }
static uint32_t fBits(float f) { uint32_t b; memcpy(&b, &f, 4); return b; }
static uint32_t msNow() { uint32_t m = millis(); return m ? m : 1; }

void bsSetRoomMin(float c) { roomMinBits = fBits(c); roomMinAt = msNow(); }   // vanuit de MQTT-taak
void bsSetRoomMax(float c) { roomMaxBits = fBits(c); roomMaxAt = msNow(); }
void bsSetNetPower(float w) { if (!isnan(w) && fabsf(w) < 50000) { netBits = fBits(w); netAt = msNow(); } }

static float freshVal(std::atomic<uint32_t> &bits, std::atomic<uint32_t> &at, uint32_t maxAge) {
  uint32_t a = at;
  if (!a || (int32_t) (millis() - a) > (int32_t) maxAge) return NAN;
  return bitsF(bits);
}

static bool timeOk() { return time(nullptr) > 1700000000; }
static uint32_t ymdOf(time_t t) {
  struct tm tm;
  localtime_r(&t, &tm);
  return (tm.tm_year + 1900) * 10000 + (tm.tm_mon + 1) * 100 + tm.tm_mday;
}
static time_t localMidnight(int addDays) {
  time_t t = time(nullptr);
  struct tm tm;
  localtime_r(&t, &tm);
  tm.tm_hour = tm.tm_min = tm.tm_sec = 0;
  tm.tm_mday += addDays;
  tm.tm_isdst = -1;
  return mktime(&tm);
}

// ------------------------------------------------------------------ prijzen inlezen (MQTT-taak)
// Dagen sinds 1970-01-01 voor een UTC-datum (Howard Hinnant)
static int64_t daysFromCivil(int y, unsigned m, unsigned d) {
  y -= m <= 2;
  const int64_t era = (y >= 0 ? y : y - 399) / 400;
  const unsigned yoe = (unsigned) (y - era * 400);
  const unsigned doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
  const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
  return era * 146097 + (int64_t) doe - 719468;
}
// "2026-11-23T14:00", "2026-11-23 14:00:00", "…Z", "…+01:00"; zonder zone = lokale tijd
static uint32_t parseTime(JsonVariantConst v) {
  if (v.is<double>() || v.is<long long>()) { double x = v.as<double>(); if (x > 1e11) x /= 1000; return x > 1.6e9 ? (uint32_t) x : 0; }
  const char *s = v.as<const char *>();
  if (!s) return 0;
  int Y, M, D, h = 0, mi = 0, se = 0;
  int n = 0;
  if (sscanf(s, "%d-%d-%d%*c%d:%d%n", &Y, &M, &D, &h, &mi, &n) < 5) {
    if (sscanf(s, "%d-%d-%d%n", &Y, &M, &D, &n) < 3) return 0;
    h = mi = 0;
  }
  const char *p = s + n;
  if (*p == ':') { se = atoi(p + 1); p++; while (isdigit((unsigned char) *p)) p++; }
  if (*p == '.') { p++; while (isdigit((unsigned char) *p)) p++; }
  if (*p == 'Z' || *p == '+' || *p == '-') {
    int off = 0;
    if (*p != 'Z') { int oh = 0, om = 0; if (sscanf(p + 1, "%2d:%2d", &oh, &om) < 2) sscanf(p + 1, "%2d%2d", &oh, &om); off = (oh * 60 + om) * 60 * (*p == '-' ? -1 : 1); }
    int64_t t = daysFromCivil(Y, M, D) * 86400 + h * 3600 + mi * 60 + se - off;
    return t > 0 ? (uint32_t) t : 0;
  }
  struct tm tm = {};
  tm.tm_year = Y - 1900; tm.tm_mon = M - 1; tm.tm_mday = D; tm.tm_hour = h; tm.tm_min = mi; tm.tm_sec = se; tm.tm_isdst = -1;
  time_t t = mktime(&tm);
  return t > 0 ? (uint32_t) t : 0;
}
static float priceOf(JsonVariantConst v) {
  if (v.is<float>() || v.is<int>()) return v.as<float>();
  if (v.is<const char *>()) return String(v.as<const char *>()).toFloat();
  if (v.is<JsonObjectConst>()) for (const char *k : {"p", "price", "prijs", "value", "total", "all_in", "allin"}) if (!v[k].isNull()) return priceOf(v[k]);
  return NAN;
}

struct Acc { uint32_t h; float sum; uint8_t n; };
static void accAdd(Acc *a, int &na, uint32_t t, float p) {
  if (!t || isnan(p)) return;
  uint32_t h = t - t % 3600;
  for (int i = 0; i < na; i++) if (a[i].h == h) { a[i].sum += p; a[i].n++; return; }
  if (na < MAXP) a[na++] = {h, p, 1};
}
// reeks getallen vanaf een starttijd; 24/48 = uren, 96/192 (of > 50) = kwartieren
static void accSeries(Acc *a, int &na, JsonArrayConst arr, time_t start) {
  size_t len = arr.size();
  uint32_t step = (len > 50) ? 900 : 3600;
  size_t i = 0;
  for (JsonVariantConst v : arr) accAdd(a, na, start + i++ * step, priceOf(v));
}
static void accArray(Acc *a, int &na, JsonArrayConst arr) {
  if (!arr.size()) return;
  JsonVariantConst first = arr[0];
  if (first.is<JsonObjectConst>()) {
    for (JsonVariantConst e : arr) {
      uint32_t t = 0;
      for (const char *k : {"t", "time", "start", "from", "startsAt", "datetime", "date", "tijd"}) if (!e[k].isNull()) { t = parseTime(e[k]); break; }
      accAdd(a, na, t, priceOf(e));
    }
  } else accSeries(a, na, arr, localMidnight(0));
}

void bsSetPrices(const String &json) {
  JsonDocument d;
  if (deserializeJson(d, json)) { logf('W', "slim", "Prijzen: geen geldige JSON"); return; }
  if (!timeOk()) { logf('W', "slim", "Prijzen ontvangen, maar de klok is nog niet gelijk gezet"); return; }
  static Acc a[MAXP];
  int na = 0;
  JsonVariantConst root = d.as<JsonVariantConst>();
  if (root.is<JsonArrayConst>()) accArray(a, na, root.as<JsonArrayConst>());
  else if (root.is<JsonObjectConst>()) {
    bool any = false;
    for (const char *k : {"today", "vandaag"}) if (root[k].is<JsonArrayConst>()) { accSeries(a, na, root[k].as<JsonArrayConst>(), localMidnight(0)); any = true; }
    for (const char *k : {"tomorrow", "morgen"}) if (root[k].is<JsonArrayConst>()) { accSeries(a, na, root[k].as<JsonArrayConst>(), localMidnight(1)); any = true; }
    if (!any) for (const char *k : {"prices", "prijzen", "data", "values"}) if (root[k].is<JsonArrayConst>()) { accArray(a, na, root[k].as<JsonArrayConst>()); break; }
  }
  if (!na) { logf('W', "slim", "Prijzen: geen bruikbare waarden gevonden"); return; }
  // ct/kWh herkennen (alles boven 3 = centen)
  float mx = 0;
  for (int i = 0; i < na; i++) mx = fmaxf(mx, fabsf(a[i].sum / a[i].n));
  float div = mx > 3.0f ? 100.0f : 1.0f;
  portENTER_CRITICAL(&priceMux);
  nStaged = 0;
  for (int i = 0; i < na && nStaged < MAXP; i++) staged[nStaged++] = {a[i].h, a[i].sum / a[i].n / div};
  portEXIT_CRITICAL(&priceMux);
  stagedReady = true;
  logf('I', "slim", "%d uurprijzen ontvangen%s", na, div > 1 ? " (in ct/kWh, omgerekend)" : "");
}

// Nieuwe prijzen samenvoegen met de bekende (hoofdlus)
static void mergePrices() {
  if (!stagedReady.exchange(false)) return;
  PriceSlot in[MAXP];
  int n;
  portENTER_CRITICAL(&priceMux);
  n = nStaged;
  memcpy(in, staged, sizeof(PriceSlot) * n);
  portEXIT_CRITICAL(&priceMux);
  uint32_t oldest = (uint32_t) time(nullptr) - 24 * 3600;
  PriceSlot all[2 * MAXP];
  int m = 0;
  for (int i = 0; i < nPrices; i++) {
    bool replaced = false;
    for (int j = 0; j < n; j++) if (in[j].h == prices[i].h) { replaced = true; break; }
    if (!replaced && prices[i].h >= oldest) all[m++] = prices[i];
  }
  for (int j = 0; j < n; j++) if (in[j].h >= oldest) all[m++] = in[j];
  for (int i = 1; i < m; i++) { PriceSlot k = all[i]; int j = i - 1; while (j >= 0 && all[j].h > k.h) { all[j + 1] = all[j]; j--; } all[j + 1] = k; }
  int start = m > MAXP ? m - MAXP : 0;
  nPrices = m - start;
  memcpy(prices, all + start, sizeof(PriceSlot) * nPrices);
  lastPlanMs = 0;    // direct opnieuw plannen
}

static float priceAt(uint32_t h) {
  for (int i = 0; i < nPrices; i++) if (prices[i].h == h) return prices[i].p;
  return NAN;
}


// ------------------------------------------------------------------ prijsplan voor 24 uur
static void makePlanNow() {
  BsInfo &b = bsInfo;
  b.timeOk = timeOk();
  if (!b.timeOk) { for (int i = 0; i < 24; i++) { b.planPrice[i] = NAN; b.pzCls[i] = 0; } b.havePrices = false; return; }
  time_t now = time(nullptr);
  uint32_t h0 = (uint32_t) now - (uint32_t) now % 3600;
  b.hour0 = h0;
  float known[24];
  int nk = 0;
  b.pricesAhead = 0;
  b.pricesUntil = 0;
  for (int i = 0; i < nPrices; i++) if (prices[i].h >= h0) { b.pricesAhead++; b.pricesUntil = prices[i].h + 3600; }
  for (int i = 0; i < 24; i++) {
    b.planPrice[i] = priceAt(h0 + i * 3600);
    if (!isnan(b.planPrice[i])) known[nk++] = b.planPrice[i];
  }
  b.havePrices = nk >= 8;
  // prijsklassen: goedkoopste en duurste 30 % van de bekende uren
  for (int i = 1; i < nk; i++) { float k = known[i]; int j = i - 1; while (j >= 0 && known[j] > k) { known[j + 1] = known[j]; j--; } known[j + 1] = k; }
  int q = (int) floorf(nk * 0.3f - 0.5f); if (q < 0) q = 0;
  float lo = nk ? known[q] : NAN, hi = nk ? known[nk - 1 - q] : NAN;
  for (int i = 0; i < 24; i++)
    b.pzCls[i] = (!b.havePrices || isnan(b.planPrice[i])) ? 0 : b.planPrice[i] <= lo ? -1 : b.planPrice[i] >= hi ? 1 : 0;
  uint32_t today = ymdOf(now);
  float ds = 0;
  int dn = 0;
  for (int i = 0; i < nPrices; i++) if (ymdOf(prices[i].h) == today) { ds += prices[i].p; dn++; }
  b.priceDayAvg = dn ? ds / dn : NAN;
  uint32_t sig = h0 ^ (b.havePrices ? 0x80000000u : 0);
  for (int i = 0; i < 24; i++) sig = sig * 31 + (b.pzCls[i] + 1) * 2;
  if (sig != planSig) { planSig = sig; bsPlanChanged = true; }
}

void bsStep() {
  uint32_t now = millis();
  float dtH = lastStepMs ? (now - lastStepMs) / 3.6e6f : 0;
  lastStepMs = now;
  mergePrices();
  float tOut = rv("buiten");
  if (!isnan(tOut)) tAvgOwn = isnan(tAvgOwn) ? tOut : tAvgOwn + (tOut - tAvgOwn) * fminf(1.0f, dtH / 6.0f);
  float tAvg = rv("buiten_gem");
  bsInfo.tAvg = isnan(tAvg) ? tAvgOwn : tAvg;
  if (!lastPlanMs || (int32_t) (now - lastPlanMs) > 300000) { lastPlanMs = msNow(); makePlanNow(); }
  bsInfo.netW = freshVal(netBits, netAt, NET_FRESH_MS);
  bsInfo.roomMin = freshVal(roomMinBits, roomMinAt, ROOM_FRESH_MS);
  bsInfo.roomMax = freshVal(roomMaxBits, roomMaxAt, ROOM_FRESH_MS);
  // dagresultaat: CV-warmte, deel in dure uren, gemiddelde prijs per kWh warmte, pauzetijd in dure uren
  if (!bsInfo.timeOk) return;
  time_t t = time(nullptr);
  uint32_t ymd = ymdOf(t);
  if (ymd != statsYmd) { statsYmd = ymd; bsInfo.heatToday = bsInfo.heatPriced = bsInfo.costHeat = bsInfo.heatExpensive = 0; bsInfo.pauseSecExpensive = 0; }
  if (dtH <= 0 || dtH >= 0.1f) return;
  int idx = bsInfo.hour0 ? (int) (((uint32_t) t - bsInfo.hour0) / 3600) : -1;
  int8_t cls = (idx >= 0 && idx < 24) ? bsInfo.pzCls[idx] : 0;
  if (cls == 1 && pzInfo.active) bsInfo.pauseSecExpensive += (uint32_t) (dtH * 3600);
  float pl = rv("warmte_cv_kw");
  float p = !isnan(pl) ? pl : (der.pTh > 0 ? der.pTh : 0.0f);
  if (der.sww || der.defrost || p <= 0) return;
  float e = p * dtH;
  bsInfo.heatToday += e;
  if (cls == 1) bsInfo.heatExpensive += e;
  float pr = priceAt((uint32_t) t - (uint32_t) t % 3600);
  if (!isnan(pr)) { bsInfo.heatPriced += e; bsInfo.costHeat += e * pr; }
}

// 5-minuutwaarden: het veld voor de vervallen blokstook blijft bestaan (bestandsformaat), altijd "geen"
uint8_t bsSampleByte() { return 0x0F; }

// Plan en invoer voor de webpagina (/api/v1/slim) en MQTT (slim/plan)
void bsSlimJson(String &out) {
  JsonDocument d;
  const BsInfo &b = bsInfo;
  auto putF = [](JsonVariant v, float x, int dec) { if (isnan(x)) v.set(nullptr); else { float m = powf(10, dec); v.set(roundf(x * m) / m); } };
  d["time_ok"] = b.timeOk;
  d["hour0"] = b.hour0;
  putF(d["net_w"].to<JsonVariant>(), b.netW, 0);
  putF(d["room_min"].to<JsonVariant>(), b.roomMin, 1);
  putF(d["room_max"].to<JsonVariant>(), b.roomMax, 1);
  putF(d["t_avg"].to<JsonVariant>(), b.tAvg, 1);
  d["have_prices"] = b.havePrices;
  d["prices_ahead"] = b.pricesAhead;
  d["prices_until"] = b.pricesUntil;
  JsonArray pl = d["plan"].to<JsonArray>();
  for (int i = 0; i < 24; i++) {
    JsonObject o = pl.add<JsonObject>();
    putF(o["p"].to<JsonVariant>(), b.planPrice[i], 4);
    o["c"] = b.pzCls[i];
  }
  JsonObject td = d["today"].to<JsonObject>();
  putF(td["heat"].to<JsonVariant>(), b.heatToday, 2);
  putF(td["heat_expensive"].to<JsonVariant>(), b.heatExpensive, 2);
  putF(td["price_heat"].to<JsonVariant>(), b.heatPriced > 0.2f ? b.costHeat / b.heatPriced : NAN, 4);
  putF(td["price_day"].to<JsonVariant>(), b.priceDayAvg, 4);
  td["pause_expensive_min"] = b.pauseSecExpensive / 60;
  td["starts"] = der.startsToday;
  td["pauses"] = pzInfo.countToday;
  td["pause_auto_min"] = pzInfo.secToday / 60;
  serializeJson(d, out);
}
