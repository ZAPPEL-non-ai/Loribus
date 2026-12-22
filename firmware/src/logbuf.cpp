// Logboek: USB-serieel + ringbuffer voor de webpagina
#include "loribus.h"
#include <time.h>

static constexpr size_t LOG_LINES = 200;
static constexpr size_t LOG_LEN = 160;
static char (*lines)[LOG_LEN] = nullptr;
static size_t head = 0, count = 0;
static portMUX_TYPE logMux = portMUX_INITIALIZER_UNLOCKED;
void (*logHook)(const char *line) = nullptr;

void logInit() {
  lines = (char (*)[LOG_LEN]) ps_calloc(LOG_LINES, LOG_LEN);
  if (!lines) lines = (char (*)[LOG_LEN]) calloc(LOG_LINES, LOG_LEN);
}

void logf(char lvl, const char *tag, const char *fmt, ...) {
  char msg[128];
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(msg, sizeof msg, fmt, ap);
  va_end(ap);
  char line[LOG_LEN];
  time_t now = time(nullptr);
  if (now > 1700000000) {
    struct tm tm;
    localtime_r(&now, &tm);
    snprintf(line, sizeof line, "%02d:%02d:%02d %c [%s] %s", tm.tm_hour, tm.tm_min, tm.tm_sec, lvl, tag, msg);
  } else {
    uint32_t s = millis() / 1000;
    snprintf(line, sizeof line, "+%lus %c [%s] %s", (unsigned long) s, lvl, tag, msg);
  }
  Serial.println(line);
  if (lines) {
    portENTER_CRITICAL(&logMux);
    strlcpy(lines[head], line, LOG_LEN);
    head = (head + 1) % LOG_LINES;
    if (count < LOG_LINES) count++;
    portEXIT_CRITICAL(&logMux);
  }
  if (logHook) logHook(line);
}

String logDump() {
  String s;
  if (!lines) return s;
  s.reserve(count * 70);
  size_t start = (head + LOG_LINES - count) % LOG_LINES;
  for (size_t i = 0; i < count; i++) {
    s += lines[(start + i) % LOG_LINES];
    s += '\n';
  }
  return s;
}

String fmtHex(const uint8_t *d, size_t n) {
  String s;
  char b[4];
  for (size_t i = 0; i < n; i++) {
    snprintf(b, sizeof b, i ? " %02X" : "%02X", d[i]);
    s += b;
  }
  return s;
}
