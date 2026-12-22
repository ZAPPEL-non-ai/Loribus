// Firmware-terugval: een nieuwe versie (na een update via de webpagina) is "op proef".
// Pas als hij 3 minuten stabiel draait én (als WiFi is ingesteld) verbonden is, wordt hij goedgekeurd.
// Crasht of herstart hij eerder, of lukt het binnen 6 minuten niet, dan start de bootloader de vorige versie.
#include "loribus.h"
#include <esp_ota_ops.h>

// Arduino keurt een nieuwe versie anders automatisch goed bij het opstarten; dat doen we zelf.
extern "C" bool verifyRollbackLater() { return true; }

static bool onTrial = false;
static const char *status = "goedgekeurd";

void otaCheckBoot() {
  const esp_partition_t *run = esp_ota_get_running_partition();
  esp_ota_img_states_t st;
  if (run && esp_ota_get_state_partition(run, &st) == ESP_OK && st == ESP_OTA_IMG_PENDING_VERIFY) {
    onTrial = true;
    status = "op proef";
    logf('W', "update", "Nieuwe firmware op proef (%s); wordt na 3 min stabiel draaien goedgekeurd", run->label);
  }
  const esp_partition_t *bad = esp_ota_get_last_invalid_partition();
  if (bad && !onTrial) {
    esp_app_desc_t d;
    char txt[96];
    if (esp_ota_get_partition_description(bad, &d) == ESP_OK)
      snprintf(txt, sizeof txt, "versie %s werkte niet; terug naar %s", d.version, LORIBUS_VERSION);
    else
      snprintf(txt, sizeof txt, "nieuwe versie werkte niet; terug naar %s", LORIBUS_VERSION);
    logf('E', "update", "Teruggevallen: %s", txt);
    alertRaise(AL_ROLLBACK, txt);
  }
}

void otaHealthLoop() {
  if (!onTrial) return;
  uint32_t up = millis();
  bool netOk = cfg.wifiSsid.isEmpty() || wifiOk();
  if (up > 3UL * 60 * 1000 && netOk) {
    if (esp_ota_mark_app_valid_cancel_rollback() == ESP_OK) {
      logf('I', "update", "Nieuwe firmware goedgekeurd");
      status = "goedgekeurd";
    }
    onTrial = false;
  } else if (up > 6UL * 60 * 1000) {
    logf('E', "update", "Nieuwe firmware krijgt geen verbinding; terug naar de vorige versie");
    historyFlush();
    delay(200);
    esp_ota_mark_app_invalid_rollback_and_reboot();
  }
}

const char *otaStatus() { return status; }

// Bij een gewone herstart (instellingen, knop) werkt de firmware kennelijk: dan eerst goedkeuren,
// anders ziet de bootloader de herstart als crash en valt hij terug.
void otaBeforeReboot() {
  if (onTrial && millis() > 30000 && esp_ota_mark_app_valid_cancel_rollback() == ESP_OK) {
    logf('I', "update", "Nieuwe firmware goedgekeurd (herstart op verzoek)");
    onTrial = false;
  }
}
