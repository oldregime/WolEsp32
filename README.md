# WOLesp32 (minimal)

Minimal ESP32 sketch that exposes a tiny HTTP endpoint to send a Wake-on-LAN (WOL) magic packet.

## What it does

- Connects ESP32 to WiFi
- Runs an HTTP server on port 80
- `GET /wake` sends a WOL magic packet (UDP broadcast) to the configured MAC address

## Setup

1. Open [WOLesp32.ino](WOLesp32.ino)
2. Set:
   - `WIFI_SSID`
   - `WIFI_PASSWORD`
   - `TARGET_MAC` (your PC NIC MAC address)
3. Flash to ESP32 (Arduino IDE or PlatformIO)

## Use

- Open Serial Monitor at `115200`
- Note the ESP32 IP address
- From your phone/PC on the same network:
  - `http://<esp32-ip>/` (status)
  - `http://<esp32-ip>/wake` (send magic packet)

## Notes (PC)

- Enable Wake-on-LAN in BIOS/UEFI and in your network adapter settings.
- Your router/switch may treat broadcast differently; if it doesn’t work, try using port `7` instead of `9`.

## Photo

One build photo is included in [photos/](photos/).
