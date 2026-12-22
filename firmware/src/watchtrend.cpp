// Volglijst-trend: elke minuut de ruwe 16-bit waarde van elke volglijstcode, 7 dagen.
// In PSRAM (726 kB) en elk uur naar /watch.bin (alleen de nieuwe rijen worden geschreven).
//
// Kolommen: elke volglijstcode krijgt een vaste kolom (32). Verdwijnt een code uit de volglijst, dan blijft de
// kolom met zijn oude meetwaarden staan tot een nieuwe code hem nodig heeft. Een kolom die opnieuw wordt
// uitgedeeld krijgt een nieuwe 'since'-tijd: rijen van vóór die tijd tellen voor die kolom niet mee.
#include "loribus.h"
#include <LittleFS.h>
#include <esp_task_wdt.h>
#include <time.h>

WtRow *wtRows = nullptr;
WtHdr wtHdr = {};
static const char *WT_FILE = "/watch.bin";
static constexpr uint32_t WT_MAGIC = 0x4C425754;   // "LBWT"
static uint32_t lastSlot = 0, lastSaveAt = 0;
static size_t savedHead = 0, unsaved = 0;          // rijen sinds de laatste keer wegschrijven
static bool fileOk = false;
static std::atomic<bool> clearReq{false};
void wtRequestClear() { clearReq = true; }

static size_t idxOf(size_t k) { return (wtHdr.head + WT_N - wtHdr.count + k) % WT_N; }   // k-de rij in tijdsvolgorde

// leeg bestand van de juiste grootte maken (één keer, in stukjes)
static bool createFile() {
  File f = LittleFS.open(WT_FILE, "w");
  if (!f) return false;
  f.write((const uint8_t *) &wtHdr, sizeof wtHdr);
  static uint8_t zero[4096];
  size_t left = WT_N * sizeof(WtRow);
  while (left) {
    size_t n = min(left, sizeof zero);
    if (f.write(zero, n) != n) { f.close(); LittleFS.remove(WT_FILE); return false; }
    left -= n;
    esp_task_wdt_reset();
  }
  f.close();
  return true;
}

void wtBegin() {
  wtRows = (WtRow *) ps_calloc(WT_N, sizeof(WtRow));
  if (!wtRows) { logf('E', "volglijst", "Geen PSRAM voor de volglijst-trend"); return; }
  wtHdr = WtHdr{};
  wtHdr.magic = WT_MAGIC;
  File f = LittleFS.open(WT_FILE, "r");
  if (f) {
    WtHdr h;
    if (f.size() == sizeof(WtHdr) + WT_N * sizeof(WtRow) && f.read((uint8_t *) &h, sizeof h) == sizeof h &&
        h.magic == WT_MAGIC && h.head < WT_N && h.count <= WT_N) {
      f.read((uint8_t *) wtRows, WT_N * sizeof(WtRow));
      wtHdr = h;
      fileOk = true;
    }
    f.close();
  }
  if (!fileOk) {
    LittleFS.remove(WT_FILE);
    fileOk = createFile();
    if (!fileOk) logf('W', "volglijst", "Kan %s niet aanmaken; trend alleen in het geheugen", WT_FILE);
  }
  savedHead = wtHdr.head;
  logf('I', "volglijst", "Trend: %u minuutwaarden bewaard", (unsigned) wtHdr.count);
}

// rijen [from, to) in de ring wegschrijven (geen omloop binnen één aanroep)
static void writeRows(File &f, size_t from, size_t to) {
  if (to <= from) return;
  f.seek(sizeof(WtHdr) + from * sizeof(WtRow));
  f.write((const uint8_t *) &wtRows[from], (to - from) * sizeof(WtRow));
}

void wtFlush() {
  if (!wtRows || !fileOk) return;
  File f = LittleFS.open(WT_FILE, "r+");
  if (!f) return;
  f.seek(0);
  f.write((const uint8_t *) &wtHdr, sizeof wtHdr);
  size_t head = wtHdr.head;
  if (unsaved >= WT_N) writeRows(f, 0, WT_N);
  else if (head >= savedHead) writeRows(f, savedHead, head);
  else { writeRows(f, savedHead, WT_N); writeRows(f, 0, head); }
  f.close();
  savedHead = head;
  unsaved = 0;
}

void wtClear() {
  wtHdr.head = wtHdr.count = 0;
  memset(wtHdr.code, 0, sizeof wtHdr.code);
  memset(wtHdr.since, 0, sizeof wtHdr.since);
  if (wtRows) memset(wtRows, 0, WT_N * sizeof(WtRow));
  savedHead = 0;
  unsaved = WT_N;
  wtFlush();
  logf('I', "volglijst", "Trend gewist");
}

// volglijstcodes aan kolommen koppelen; geeft per volglijstpositie de kolom (−1 = geen plek)
static void syncSlots(int8_t *colOf, size_t n, uint32_t now) {
  bool inList[WT_SLOTS] = {};
  for (size_t i = 0; i < n; i++) {
    colOf[i] = -1;
    for (int c = 0; c < WT_SLOTS; c++) if (wtHdr.code[c] == cfg.watch[i]) { colOf[i] = c; inList[c] = true; break; }
  }
  for (size_t i = 0; i < n; i++) {
    if (colOf[i] >= 0) continue;
    // vrije kolom: nooit gebruikt, anders de kolom waarvan de code het langst geleden is uitgedeeld
    int best = -1;
    for (int c = 0; c < WT_SLOTS; c++) {
      if (inList[c]) continue;
      if (wtHdr.code[c] == 0) { best = c; break; }
      if (best < 0 || wtHdr.since[c] < wtHdr.since[best]) best = c;
    }
    if (best < 0) continue;
    wtHdr.code[best] = cfg.watch[i];
    wtHdr.since[best] = now;
    inList[best] = true;
    colOf[i] = best;
  }
}

void wtLoop() {
  if (!wtRows) return;
  if (clearReq) { clearReq = false; wtClear(); }
  if (!historyTimeValid()) return;
  uint32_t t = time(nullptr), slot = t / 60;
  if (slot != lastSlot) {
    bool first = lastSlot == 0;
    lastSlot = slot;
    size_t n = min(cfg.watch.size(), watchVals.size());
    if (!first && n && loriaOnline) {      // eerste minuut na opstarten overslaan: nog geen verse waarden
      int8_t colOf[WT_SLOTS];
      n = min(n, (size_t) WT_SLOTS);
      syncSlots(colOf, n, slot * 60);
      WtRow &r = wtRows[wtHdr.head];
      memset(&r, 0, sizeof r);
      r.t = slot * 60;
      uint32_t ms = millis(), maxAge = (uint32_t) cfg.pollSeconds * 2000UL + 3000;
      for (size_t i = 0; i < n; i++) {
        const WatchVal &w = watchVals[i];
        int c = colOf[i];
        if (c < 0 || w.err || !w.okAt || ms - w.okAt > maxAge || w.len < 1) continue;
        r.v[c] = w.len >= 2 ? (uint16_t) (w.raw[0] << 8 | w.raw[1]) : w.raw[0];
        r.mask |= 1UL << c;
      }
      wtHdr.head = (wtHdr.head + 1) % WT_N;
      if (wtHdr.count < WT_N) wtHdr.count++;
      unsaved++;
    }
  }
  uint32_t now = millis();
  if (now - lastSaveAt > 60UL * 60 * 1000) { lastSaveAt = now; wtFlush(); }
}

size_t wtRange(uint32_t from, size_t &start) {
  size_t cnt = wtHdr.count, k = cnt;
  while (k > 0 && wtRows[idxOf(k - 1)].t >= from) k--;   // van achteren zoeken: meestal de laatste uren
  start = idxOf(k);
  return cnt - k;
}
