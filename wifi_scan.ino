#include <WiFi.h>

const char* authName(wifi_auth_mode_t a) {
  switch (a) {
    case WIFI_AUTH_OPEN:            return "OPEN";
    case WIFI_AUTH_WEP:             return "WEP";
    case WIFI_AUTH_WPA_PSK:         return "WPA";
    case WIFI_AUTH_WPA2_PSK:        return "WPA2";
    case WIFI_AUTH_WPA_WPA2_PSK:    return "WPA/WPA2";
    case WIFI_AUTH_WPA2_ENTERPRISE: return "WPA2-ENT";
    case WIFI_AUTH_WPA3_PSK:        return "WPA3";
    case WIFI_AUTH_WPA2_WPA3_PSK:   return "WPA2/WPA3";
#if defined(WIFI_AUTH_WAPI_PSK)
    case WIFI_AUTH_WAPI_PSK:        return "WAPI";
#endif
    default:                        return "UNKNOWN";
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);

  WiFi.mode(WIFI_STA);
  WiFi.disconnect(true, true);   // drop any connection & erase old config
  WiFi.setSleep(false);          // keep radio awake for faster scans
  delay(200);

  Serial.println("\nESP32 WiFi Scanner – listing APs with details");
  Serial.println("Idx  SSID                       BSSID               CH  RSSI  Auth        Hidden");
  Serial.println("----------------------------------------------------------------------------------");
}

void loop() {
  Serial.println("\nScanning...");
  // synchronous scan, include hidden SSIDs
  int n = WiFi.scanNetworks(/*async=*/false, /*hidden=*/true);

  if (n <= 0) {
    Serial.println("No networks found.");
  } else {
    for (int i = 0; i < n; ++i) {
      String ssid = WiFi.SSID(i);
      const uint8_t *bssid = WiFi.BSSID(i);
      int rssi = WiFi.RSSI(i);
      int channel = WiFi.channel(i);
      wifi_auth_mode_t auth = (wifi_auth_mode_t)WiFi.encryptionType(i);


      bool hidden = false;
#if ARDUINO_ESP32_RELEASE_2_0_0
      hidden = WiFi.isHidden(i);
#else
#endif

      char bssidStr[18];
      sprintf(bssidStr, "%02X:%02X:%02X:%02X:%02X:%02X",
              bssid[0], bssid[1], bssid[2], bssid[3], bssid[4], bssid[5]);

      char line[160];
      snprintf(line, sizeof(line), "[%2d] %-26s %-17s %3d %5d  %-10s  %s",
               i,
               ssid.c_str(),
               bssidStr,
               channel,
               rssi,
               authName(auth),
               hidden ? "YES" : "NO");
      Serial.println(line);
    }
  }

  WiFi.scanDelete();
  delay(3000);  // rescan every 3 seconds
}