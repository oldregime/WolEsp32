#include <WiFi.h>
#include <WebServer.h>
#include <WiFiUdp.h>

// --- Configure ---
const char* WIFI_SSID = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// Target PC MAC address (Wake-on-LAN)
// Example: 0xAA,0xBB,0xCC,0xDD,0xEE,0xFF
static const uint8_t TARGET_MAC[6] = { 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF };

// WOL typically uses UDP port 9 (or 7)
static const uint16_t WOL_PORT = 9;

WebServer server(80);
WiFiUDP udp;

static void sendWakeOnLan(const uint8_t mac[6]) {
  uint8_t packet[102];

  // 6 bytes of 0xFF
  for (int i = 0; i < 6; i++) packet[i] = 0xFF;

  // 16 repetitions of MAC
  for (int i = 0; i < 16; i++) {
    for (int j = 0; j < 6; j++) {
      packet[6 + i * 6 + j] = mac[j];
    }
  }

  IPAddress broadcastIp(255, 255, 255, 255);
  udp.beginPacket(broadcastIp, WOL_PORT);
  udp.write(packet, sizeof(packet));
  udp.endPacket();
}

static String macToString(const uint8_t mac[6]) {
  char buf[18];
  snprintf(buf, sizeof(buf), "%02X:%02X:%02X:%02X:%02X:%02X",
           mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
  return String(buf);
}

static void handleRoot() {
  String body;
  body += "WOL ESP32 is running.\n\n";
  body += "Target MAC: " + macToString(TARGET_MAC) + "\n";
  body += "WiFi IP: " + WiFi.localIP().toString() + "\n\n";
  body += "Endpoints:\n";
  body += "  GET /wake   -> send Wake-on-LAN magic packet\n";

  server.send(200, "text/plain", body);
}

static void handleWake() {
  sendWakeOnLan(TARGET_MAC);

  Serial.print("[WOL] Sent magic packet to ");
  Serial.println(macToString(TARGET_MAC));

  server.send(200, "text/plain", "OK: magic packet sent\n");
}

static void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);

  Serial.print("[WiFi] Connecting to ");
  Serial.println(WIFI_SSID);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  const uint32_t start = millis();
  while (WiFi.status() != WL_CONNECTED) {
    delay(250);
    Serial.print('.');
    if (millis() - start > 20000) {
      Serial.println("\n[WiFi] Failed to connect (timeout)");
      return;
    }
  }

  Serial.println("\n[WiFi] Connected");
  Serial.print("[WiFi] IP: ");
  Serial.println(WiFi.localIP());
}

void setup() {
  Serial.begin(115200);
  delay(200);

  connectWiFi();

  // Bind UDP (not strictly required for sending, but harmless)
  udp.begin(WOL_PORT);

  server.on("/", HTTP_GET, handleRoot);
  server.on("/wake", HTTP_GET, handleWake);
  server.begin();

  Serial.println("[HTTP] Server started");
}

void loop() {
  server.handleClient();
}
