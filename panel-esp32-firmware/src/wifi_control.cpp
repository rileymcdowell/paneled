#include "wifi_control.h"
#include "identification.h"
#include <WiFi.h>
#if defined(__has_include)
#  if !__has_include("wifi_credentials.h")
#    error "Missing include/wifi_credentials.h. Copy include/wifi_credentials.example.h to include/wifi_credentials.h and set your WiFi name and password."
#  endif
#endif
#include "wifi_credentials.h"

// Compile-time string comparison, used to reject the placeholder credentials.
constexpr bool strEqual(const char* a, const char* b) {
  return *a == *b && (*a == '\0' || strEqual(a + 1, b + 1));
}
static_assert(!strEqual(WIFI_SSID_VALUE, "YOUR_WIFI_SSID"),
              "WiFi name is still the placeholder. Set WIFI_SSID_VALUE in include/wifi_credentials.h.");
static_assert(!strEqual(WIFI_PASSWORD_VALUE, "YOUR_WIFI_PASSWORD"),
              "WiFi password is still the placeholder. Set WIFI_PASSWORD_VALUE in include/wifi_credentials.h.");

const char* WIFI_SSID = WIFI_SSID_VALUE;
const char* WIFI_PASSWORD = WIFI_PASSWORD_VALUE;

WifiControl::WifiControl(Identification& identification) {
  identification_ = &identification;
}

void WifiControl::setupWifi() {
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  WiFi.setHostname(this->identification_->getHostname());
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Establishing connection to WiFi...");
  }
  Serial.println("Connected to network");
  Serial.println(WiFi.localIP());
}
