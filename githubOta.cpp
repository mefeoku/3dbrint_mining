#include "githubOta.h"
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <HTTPUpdate.h>
#include <Update.h>
#include <ArduinoJson.h>

#include "farmManager.h"
#include "mining.h"
#include "drivers/displays/display.h"
#include "drivers/storage/storage.h"
#include "drivers/devices/device.h"

extern TSettings Settings;

static String g_lastCheckedVer = "";
static String g_latestBinUrl = "";
static String g_latestNotes = "";
static bool g_updateAvailable = false;
static unsigned long g_lastCheckTime = 0;
static bool g_otaInProgress = false;
static bool g_checkInProgress = false;
static volatile bool g_autoCheckPending = true;
static unsigned long g_autoCheckNotBefore = 0;
static unsigned long g_otaAutoFailAt = 0;
static size_t g_otaCurBytes = 0;
static size_t g_otaTotalBytes = 0;
static int g_otaPercent = 0;
static String g_otaStage = "";
static int g_otaLastDrawnPct = -1;
static unsigned long g_otaLastDrawMs = 0;

String otaGetLatestVer() { return g_lastCheckedVer; }
String otaGetLatestNotes() { return g_latestNotes; }
bool otaHasUpdate() { return g_updateAvailable; }
bool otaIsInProgress() { return g_otaInProgress; }

String otaGetHardwareKey() {
  String chip = "";
#if defined(CONFIG_IDF_TARGET_ESP32C3)
  chip = "esp32c3";
#elif defined(CONFIG_IDF_TARGET_ESP32)
  chip = "esp32";
#else
  chip = "esp32c3";
#endif

  String variant = "";
#if (CURRENT_BUILD_PROFILE == BUILD_PROFILE_HEADLESS) || defined(CUSTOM_ESP32_C3_NO_DISPLAY) || defined(NO_DISPLAY)
  variant = "headless";
#elif (CURRENT_BUILD_PROFILE == BUILD_PROFILE_BUTONLU) || defined(ENABLE_CAP_BUTTONS)
  variant = "butonlu";
#else
  variant = "oled";
#endif

  return chip + "_" + variant;
}

String otaGetHardwareTitle() {
  String title = "";
#if defined(CONFIG_IDF_TARGET_ESP32C3)
  title = "ESP32-C3 Supermini";
#elif defined(CONFIG_IDF_TARGET_ESP32)
  title = "ESP32 DevKit v1 Dual-Core";
#else
  title = "ESP32";
#endif

#if (CURRENT_BUILD_PROFILE == BUILD_PROFILE_HEADLESS) || defined(CUSTOM_ESP32_C3_NO_DISPLAY) || defined(NO_DISPLAY)
  title += " (Ekransiz / LED)";
#elif (CURRENT_BUILD_PROFILE == BUILD_PROFILE_BUTONLU) || defined(ENABLE_CAP_BUTTONS)
  title += " (0.96 OLED + Buton)";
#else
  title += " (0.96 OLED)";
#endif

  return title;
}

// Versiyon karsilastirma (v2.2.0 vs v2.1.0 vb.)
static bool isVersionNewer(const String& newV, const String& currentV) {
  String n = newV;
  String c = currentV;
  n.replace("v", ""); n.replace("V", ""); n.trim();
  c.replace("v", ""); c.replace("V", ""); c.trim();
  int nMajor = 0, nMinor = 0, nPatch = 0;
  int cMajor = 0, cMinor = 0, cPatch = 0;
  sscanf(n.c_str(), "%d.%d.%d", &nMajor, &nMinor, &nPatch);
  sscanf(c.c_str(), "%d.%d.%d", &cMajor, &cMinor, &cPatch);
  if (nMajor > cMajor) return true;
  if (nMajor == cMajor && nMinor > cMinor) return true;
  if (nMajor == cMajor && nMinor == cMinor && nPatch > cPatch) return true;
  return false;
}

bool otaCheckUpdate(String& outNewVer, String& outBinUrl, String& outNotes, bool& outHasUpdate) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("[OTA] WiFi bagli degil, guncelleme kontrol edilemiyor.");
    outHasUpdate = false;
    return false;
  }

  Serial.println("[OTA] GitHub versiyonu sorgulaniyor: " GITHUB_OTA_MANIFEST_URL);
  WiFiClientSecure client;
  client.setInsecure();
  client.setTimeout(10000);

  HTTPClient https;
  if (!https.begin(client, GITHUB_OTA_MANIFEST_URL)) {
    Serial.println("[OTA] HTTPS baglantisi baslatilamadi!");
    outHasUpdate = false;
    return false;
  }

  https.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  int httpCode = https.GET();
  if (httpCode != HTTP_CODE_OK) {
    Serial.printf("[OTA] HTTP Hatasi: %d\n", httpCode);
    https.end();
    outHasUpdate = false;
    return false;
  }

  String payload = https.getString();
  https.end();

  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, payload);
  if (err) {
    Serial.printf("[OTA] JSON parse hatasi: %s\n", err.c_str());
    outHasUpdate = false;
    return false;
  }

  String newVer = doc["version"] | "";
  String notes = doc["release_notes"] | "";
  String hwKey = otaGetHardwareKey();
  String binUrl = "";

  if (doc["firmware"].is<JsonObject>()) {
    binUrl = doc["firmware"][hwKey] | "";
    if (binUrl.length() == 0) {
      // Fallback
      binUrl = doc["firmware"]["default"] | "";
    }
  }

  if (binUrl.length() > 0 && !binUrl.startsWith("http")) {
    binUrl = "https://raw.githubusercontent.com/" GITHUB_OTA_DEFAULT_REPO "/" GITHUB_OTA_BRANCH "/" + binUrl;
  }

  outNewVer = newVer;
  outBinUrl = binUrl;
  outNotes = notes;

  String currentVerStr = OTA_CURRENT_VER;
  outHasUpdate = isVersionNewer(newVer, currentVerStr);

  g_lastCheckedVer = newVer;
  g_latestBinUrl = binUrl;
  g_latestNotes = notes;
  g_updateAvailable = outHasUpdate;
  g_lastCheckTime = millis();

  Serial.printf("[OTA] Kontrol Sonucu: Donanim=%s | Mevcut=%s | GitHub=%s | Guncelleme Var Mi=%s\n",
                hwKey.c_str(), currentVerStr.c_str(), newVer.c_str(), outHasUpdate ? "EVET" : "HAYIR");

  return true;
}

bool otaPerformGithubUpdate(const String& binUrl) {
  if (binUrl.length() == 0 || WiFi.status() != WL_CONNECTED) {
    return false;
  }

  g_otaInProgress = true;
  g_otaCurBytes = 0;
  g_otaTotalBytes = 0;
  g_otaPercent = 0;
  g_otaStage = "GitHub Baglaniyor...";
  g_otaLastDrawnPct = -1;
  g_otaLastDrawMs = 0;
  is_mining_paused_flag = true;
  showOtaProgressScreen(g_otaStage.c_str(), 0, 0, 0, g_lastCheckedVer.c_str());
  Serial.printf("[OTA] Guncelleme baslatiliyor: %s\n", binUrl.c_str());

  WiFiClientSecure client;
  client.setInsecure();
  client.setTimeout(25000);

#if defined(LED_PIN) && defined(ACTIVE_LED)
  httpUpdate.setLedPin(LED_PIN, ACTIVE_LED);
#endif
  httpUpdate.rebootOnUpdate(false); // Once mesaji basalim sonra kendimiz restart ederiz

  httpUpdate.onStart([]() {
    g_otaStage = "Indirme Basladi...";
    g_otaLastDrawnPct = -1;
    showOtaProgressScreen(g_otaStage.c_str(), 0, 0, 0, g_lastCheckedVer.c_str());
  });
  httpUpdate.onProgress([](int cur, int total) {
    g_otaCurBytes = (cur > 0) ? (size_t)cur : 0;
    g_otaTotalBytes = (total > 0) ? (size_t)total : 0;
    int pct = (total > 0) ? (int)(((uint64_t)cur * 100ULL) / (uint64_t)total) : 0;
    if (pct > 100) pct = 100;
    g_otaPercent = pct;
    g_otaStage = (pct >= 98) ? "Flash Dogrulaniyor..." : "Yukleniyor...";
    unsigned long now = millis();
    if (pct == 0 || pct == 100 || pct >= g_otaLastDrawnPct + 2 || (now - g_otaLastDrawMs) >= 250UL) {
      g_otaLastDrawnPct = pct;
      g_otaLastDrawMs = now;
      showOtaProgressScreen(g_otaStage.c_str(), pct, g_otaCurBytes, g_otaTotalBytes, g_lastCheckedVer.c_str());
    }
  });
  httpUpdate.onEnd([]() {
    g_otaPercent = 100;
    g_otaStage = "Flash Tamamlandi!";
    showOtaProgressScreen(g_otaStage.c_str(), 100, g_otaTotalBytes, g_otaTotalBytes, g_lastCheckedVer.c_str());
  });
  httpUpdate.onError([](int err) {
    g_otaStage = "Hata! Kod: " + String(err);
    showOtaProgressScreen(g_otaStage.c_str(), g_otaPercent, g_otaCurBytes, g_otaTotalBytes, nullptr);
  });

  t_httpUpdate_return ret = httpUpdate.update(client, binUrl);

  switch (ret) {
    case HTTP_UPDATE_FAILED:
      Serial.printf("[OTA] Guncelleme Basarisiz! Hata (%d): %s\n",
                    httpUpdate.getLastError(), httpUpdate.getLastErrorString().c_str());
      showOtaProgressScreen("Guncelleme Basarisiz!", g_otaPercent, g_otaCurBytes, g_otaTotalBytes, nullptr);
      delay(2500);
      g_otaInProgress = false;
      is_mining_paused_flag = false;
      return false;

    case HTTP_UPDATE_NO_UPDATES:
      Serial.println("[OTA] Cihaz zaten guncel.");
      g_otaInProgress = false;
      is_mining_paused_flag = false;
      return false;

    case HTTP_UPDATE_OK:
      Serial.println("[OTA] Guncelleme Basarili! Yeniden baslatiliyor...");
      showOtaProgressScreen("Basarili! Yeniden...", 100, g_otaTotalBytes, g_otaTotalBytes, g_lastCheckedVer.c_str());
      delay(1200);
      ESP.restart();
      return true;
  }

  g_otaInProgress = false;
  is_mining_paused_flag = false;
  return false;
}

void otaRegisterRoutes(WebServer* server) {
  if (!server) return;

  // OTA Durum Sorgulama
  server->on("/api/ota/status", HTTP_GET, [server]() {
    JsonDocument doc;
    doc["ok"] = true;
    doc["currentVer"] = OTA_CURRENT_VER;
    doc["releaseNotes"] = OTA_RELEASE_NOTES;
    doc["hwKey"] = otaGetHardwareKey();
    doc["hwTitle"] = otaGetHardwareTitle();
    doc["latestVer"] = g_lastCheckedVer;
    doc["latestNotes"] = g_latestNotes;
    doc["hasUpdate"] = g_updateAvailable;
    doc["binUrl"] = g_latestBinUrl;
    doc["inProgress"] = g_otaInProgress;
    doc["otaStage"] = g_otaStage;
    doc["otaPercent"] = g_otaPercent;
    doc["otaCurBytes"] = g_otaCurBytes;
    doc["otaTotalBytes"] = g_otaTotalBytes;

    String out;
    serializeJson(doc, out);
    server->sendHeader(F("Cache-Control"), F("no-store"));
    server->send(200, F("application/json; charset=utf-8"), out);
  });

  // GitHub'dan Yeni Surum Sorgula (GET veya POST)
  server->on("/api/ota/check", HTTP_ANY, [server]() {
    String newVer, binUrl, notes;
    bool hasUpdate = false;
    bool ok = otaCheckUpdate(newVer, binUrl, notes, hasUpdate);

    JsonDocument doc;
    doc["ok"] = ok;
    doc["currentVer"] = OTA_CURRENT_VER;
    doc["releaseNotes"] = OTA_RELEASE_NOTES;
    doc["hwKey"] = otaGetHardwareKey();
    doc["hwTitle"] = otaGetHardwareTitle();
    doc["latestVer"] = newVer;
    doc["latestNotes"] = notes;
    doc["hasUpdate"] = hasUpdate;
    doc["binUrl"] = binUrl;

    String out;
    serializeJson(doc, out);
    server->sendHeader(F("Cache-Control"), F("no-store"));
    server->send(200, F("application/json; charset=utf-8"), out);
  });

  // Bu Cihaz Icin GitHub OTA Baslat
  server->on("/api/ota/start", HTTP_POST, [server]() {
    if (g_otaInProgress) {
      server->send(400, F("application/json"), F("{\"ok\":false,\"msg\":\"Guncelleme zaten suruyor\"}"));
      return;
    }

    String url = g_latestBinUrl;
    if (server->hasArg("url")) {
      url = server->arg("url");
    }

    if (url.length() == 0) {
      String newVer, notes;
      bool hasUpdate;
      otaCheckUpdate(newVer, url, notes, hasUpdate);
    }

    if (url.length() == 0) {
      server->send(400, F("application/json"), F("{\"ok\":false,\"msg\":\"Firmware URL bulunamadi\"}"));
      return;
    }

    server->send(200, F("application/json"), F("{\"ok\":true,\"msg\":\"Guncelleme baslatildi, kart yeniden baslayacak...\"}"));

    // Async baslatabilmek icin kisa gecikme ile task aciyoruz
    xTaskCreate([](void* p) {
      String* pUrl = (String*)p;
      delay(500);
      otaPerformGithubUpdate(*pUrl);
      delete pUrl;
      vTaskDelete(NULL);
    }, "ota_task", 8192, new String(url), 5, NULL);
  });

  // Manuel Tarayicidan .bin Dosyasi Yukleme Formu (GET /update)
  server->on("/update", HTTP_GET, [server]() {
    String html = F("<!DOCTYPE html><html lang='tr'><head><meta charset='utf-8'><title>3dbrint Manuel OTA</title>"
                    "<meta name='viewport' content='width=device-width,initial-scale=1'>"
                    "<link rel='icon' type='image/png' href='/logo.png'>"
                    "<style>*{box-sizing:border-box;margin:0;padding:0;}"
                    "body{background:#05060a;background-image:radial-gradient(circle at 50% 20%,rgba(247,147,26,0.14),transparent 55%);"
                    "color:#f3f4f6;font-family:-apple-system,BlinkMacSystemFont,'Segoe UI',Roboto,sans-serif;min-height:100vh;"
                    "display:flex;align-items:center;justify-content:center;padding:20px;}"
                    ".box{max-width:440px;width:100%;background:rgba(15,17,26,0.92);padding:28px 24px;border-radius:20px;"
                    "border:1px solid rgba(255,255,255,0.08);border-top:2px solid #f7931a;text-align:center;"
                    "box-shadow:0 20px 50px rgba(0,0,0,0.65);}"
                    ".logo{width:68px;height:68px;margin:0 auto 14px;border-radius:16px;background:#0a0b10;"
                    "border:1px solid rgba(247,147,26,0.3);padding:8px;display:flex;align-items:center;justify-content:center;}"
                    ".logo img{width:100%;height:100%;object-fit:contain;}"
                    "h2{font-size:19px;font-weight:800;color:#fff;margin-bottom:6px;}"
                    "p{font-size:13px;color:#9ca3af;margin-bottom:18px;line-height:1.5;}"
                    "input[type=file]{margin-bottom:14px;padding:12px;background:#0b0c13;border:1px dashed rgba(247,147,26,0.45);"
                    "border-radius:12px;color:#fff;width:100%;font-size:13px;cursor:pointer;}"
                    "button{background:linear-gradient(135deg,#f7931a,#e87a08);color:#000;border:0;padding:13px;font-weight:800;"
                    "border-radius:12px;cursor:pointer;width:100%;font-size:14px;}"
                    ".bar{display:none;height:8px;background:#151822;border-radius:999px;overflow:hidden;margin:14px 0 8px;}"
                    ".bar i{display:block;height:100%;width:0%;background:linear-gradient(90deg,#f7931a,#4ade80);transition:width 0.15s;}"
                    "#st{font-size:12px;color:#9ca3af;margin-top:6px;}"
                    "a{color:#f7931a;text-decoration:none;display:inline-block;margin-top:16px;font-size:13px;font-weight:600;}</style></head>"
                    "<body><div class='box'><div class='logo'><img src='/logo.png' alt='3d brint'></div>"
                    "<h2>Manuel Firmware Yükleme</h2>"
                    "<p>Derlenmiş <b>.bin</b> dosyasını seçip kablosuz olarak cihaza yükleyin.</p>"
                    "<form id='f'><input id='fi' type='file' name='update' accept='.bin' required>"
                    "<button id='sb' type='submit'>Firmware Yükle ve Yeniden Başlat</button></form>"
                    "<div id='bar' class='bar'><i id='bi'></i></div><div id='st'></div>"
                    "<a href='/'>&larr; Farm Paneline Dön</a></div>"
                    "<script>document.getElementById('f').onsubmit=function(e){e.preventDefault();"
                    "var fi=document.getElementById('fi');if(!fi.files.length)return;"
                    "var fd=new FormData();fd.append('update',fi.files[0]);"
                    "var xhr=new XMLHttpRequest();document.getElementById('bar').style.display='block';"
                    "document.getElementById('sb').disabled=true;"
                    "xhr.upload.onprogress=function(ev){if(ev.lengthComputable){"
                    "var p=Math.round((ev.loaded/ev.total)*100);document.getElementById('bi').style.width=p+'%';"
                    "document.getElementById('st').textContent='Yükleniyor: %'+p;}};"
                    "xhr.onload=function(){document.getElementById('st').style.color='#4ade80';"
                    "document.getElementById('st').textContent=xhr.responseText||'Tamamlandı!';"
                    "setTimeout(function(){location.href='/';},4000);};"
                    "xhr.onerror=function(){document.getElementById('st').style.color='#f87171';"
                    "document.getElementById('st').textContent='Yükleme hatası!';document.getElementById('sb').disabled=false;};"
                    "xhr.open('POST','/update?size='+fi.files[0].size,true);xhr.send(fd);};</script></body></html>");
    server->send(200, F("text/html; charset=utf-8"), html);
  });

  // Manuel Tarayicidan .bin Dosyasi Yukleme (Web OTA POST)
  server->on("/update", HTTP_POST, [server]() {
    server->sendHeader("Connection", "close");
    bool failed = Update.hasError();
    if (!failed) {
      showOtaProgressScreen("Basarili! Yeniden...", 100, g_otaCurBytes, g_otaTotalBytes > 0 ? g_otaTotalBytes : g_otaCurBytes, nullptr);
    } else {
      showOtaProgressScreen("Guncelleme Basarisiz!", g_otaPercent, g_otaCurBytes, g_otaTotalBytes, nullptr);
    }
    server->send(200, "text/plain", failed ? "Guncelleme Basarisiz!" : "Guncelleme Basarili! Yeniden baslatiliyor...");
    delay(1200);
    g_otaInProgress = false;
    ESP.restart();
  }, [server]() {
    HTTPUpload& upload = server->upload();
    if (upload.status == UPLOAD_FILE_START) {
      Serial.printf("[WEB OTA] Dosya yukleniyor: %s\n", upload.filename.c_str());
      g_otaInProgress = true;
      is_mining_paused_flag = true;
      g_otaCurBytes = 0;
      g_otaTotalBytes = server->hasArg("size") ? (size_t)server->arg("size").toInt() : 0;
      g_otaPercent = 0;
      g_otaStage = "Dosya Yukleniyor...";
      g_otaLastDrawnPct = -1;
      g_otaLastDrawMs = 0;
      showOtaProgressScreen(g_otaStage.c_str(), 0, 0, g_otaTotalBytes, nullptr);
      if (!Update.begin(UPDATE_SIZE_UNKNOWN)) {
        Update.printError(Serial);
      }
    } else if (upload.status == UPLOAD_FILE_WRITE) {
      if (Update.write(upload.buf, upload.currentSize) != upload.currentSize) {
        Update.printError(Serial);
      }
      g_otaCurBytes += upload.currentSize;
      int pct = (g_otaTotalBytes > 0) ? (int)(((uint64_t)g_otaCurBytes * 100ULL) / (uint64_t)g_otaTotalBytes) : 0;
      if (pct > 99) pct = 99;
      g_otaPercent = pct;
      unsigned long now = millis();
      if (pct >= g_otaLastDrawnPct + 3 || (now - g_otaLastDrawMs) >= 300UL) {
        g_otaLastDrawnPct = pct;
        g_otaLastDrawMs = now;
        showOtaProgressScreen("Web OTA Yukleniyor...", pct, g_otaCurBytes, g_otaTotalBytes, nullptr);
      }
    } else if (upload.status == UPLOAD_FILE_END) {
      if (Update.end(true)) {
        Serial.printf("[WEB OTA] Basarili: %u bayt yuklendi.\n", upload.totalSize);
        g_otaCurBytes = upload.totalSize;
        if (g_otaTotalBytes == 0) g_otaTotalBytes = upload.totalSize;
        g_otaPercent = 100;
        showOtaProgressScreen("Flash Tamamlandi!", 100, g_otaCurBytes, g_otaTotalBytes, nullptr);
      } else {
        Update.printError(Serial);
        showOtaProgressScreen("Flash Hatasi!", g_otaPercent, g_otaCurBytes, g_otaTotalBytes, nullptr);
      }
      is_mining_paused_flag = false;
    }
  });
}

void otaTriggerBootOrConnectCheck() {
  uint8_t m[6] = {0};
  WiFi.macAddress(m);
  // 11+ kart ayni anda GitHub'a yuklenmesin diye MAC bazli 3-11 sn kademeli gecikme
  unsigned long staggerMs = 3000UL + (unsigned long)(m[5] % 12) * 700UL;
  g_autoCheckNotBefore = millis() + staggerMs;
  g_autoCheckPending = true;
}

void otaCheckPeriodic() {
  if (WiFi.status() != WL_CONNECTED || g_otaInProgress || g_checkInProgress) return;
  unsigned long now = millis();
  if (now < 12000UL) return; // Acilis, farm secimi ve havuz baglantisi tamamlansin

  bool shouldRun = false;
  if (g_autoCheckPending && (long)(now - g_autoCheckNotBefore) >= 0) {
    g_autoCheckPending = false;
    shouldRun = true;
  } else {
    unsigned long interval = (g_lastCheckedVer.length() > 0) ? 3600000UL : 300000UL; // 1 saat / basarisizsa 5 dk
    if (g_lastCheckTime == 0 || (now - g_lastCheckTime) >= interval) {
      shouldRun = true;
    }
  }

  if (shouldRun) {
    g_lastCheckTime = now;
    g_checkInProgress = true;
    xTaskCreate([](void* p) {
      String nv, bu, nt;
      bool hu = false;
      bool ok = otaCheckUpdate(nv, bu, nt, hu);
      if (ok && hu && bu.length() > 0 && !g_otaInProgress) {
        if (g_otaAutoFailAt == 0 || (millis() - g_otaAutoFailAt) >= 900000UL) {
          Serial.printf("[AUTO-OTA] Yeni surum bulundu (v%s). Otomatik guncelleme baslatiliyor...\n", nv.c_str());
          if (!otaPerformGithubUpdate(bu)) {
            g_otaAutoFailAt = millis();
          }
        }
      }
      g_checkInProgress = false;
      vTaskDelete(NULL);
    }, "ota_chk_task", 8192, NULL, 2, NULL);
  }
}
