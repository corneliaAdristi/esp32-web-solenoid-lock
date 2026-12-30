# ESP32 Web-Controlled Solenoid Lock

Firmware for an ESP32 that opens a solenoid lock from a web page on the local network.

It comes from a group design project (Design Project 2, Department of Electrical Engineering, Universitas Indonesia, 2022). The project was a storage cabinet for lab components: a borrower scans a code on the cabinet with a phone, fills in a loan form, and the cabinet unlocks. This repository holds the lock firmware only.

## How it works

1. The ESP32 joins a Wi-Fi network and prints its IP address on the serial monitor.
2. It serves one page with the lock status and two buttons, OPEN and CLOSE.
3. OPEN switches on the relay that powers the solenoid, so the lock releases.
4. After 2 seconds the relay switches off again and the lock closes by itself. CLOSE does the same immediately.

The timer is non-blocking, so the web server keeps answering while the lock is open.

| Route | Action |
|---|---|
| `/` | show the page with the current status |
| `/on` | open the lock for `OPEN_TIME_MS` |
| `/off` | close the lock now |

## Hardware

The sketch assumes a relay module on GPIO 4. A typical setup:

| ESP32 | Connects to |
|---|---|
| GPIO 4 | relay module IN |
| 5 V (VIN) | relay module VCC |
| GND | relay module GND, shared with the solenoid supply ground |

The relay contact (COM and NO) goes in series with the solenoid and its own supply, usually 12 V. Put a flyback diode across the solenoid coil.

## Setup

1. Install the Arduino IDE and the ESP32 board package (Arduino core for ESP32). No extra libraries are needed. `WiFi.h` and `WebServer.h` come with the core.
2. Open `solenoid_lock/solenoid_lock.ino`.
3. Fill in `WIFI_SSID` and `WIFI_PASS`.
4. If the relay module is active low, set `RELAY_ON` to `LOW`.
5. Upload, open the serial monitor at 115200 baud and browse to the printed address.

## Status

The sketch in this repository is a corrected version of the coursework prototype (see below). It passes a C++ syntax check against stand-in headers. It has not been compiled with the ESP32 core or run on the hardware in this form.

## Limitations

This is a prototype for a trusted local network.

* There is no login. Anyone on the same network can open the lock.
* The page is served over plain HTTP.
* The lock is triggered by a GET request, so a link, a browser preload or a page refresh can trigger it.

A real deployment would need authentication, HTTPS and a POST request with a token for the open action.

## Changes from the coursework version

The first prototype mixed two different server libraries (`WiFiServer` objects with `WebServer` calls) and did not compile. This version keeps its design, an OPEN button that releases the lock for 2 seconds, and fixes the code:

* uses the `WebServer` library consistently
* gives every action its own route (the prototype registered `/` twice)
* replaces the blocking `delay(2000)` with a timer based on `millis()`
* serves valid HTML and shows the lock status
* keeps Wi-Fi credentials as placeholders

## References

* [Arduino core for ESP32](https://github.com/espressif/arduino-esp32), `WiFi` and `WebServer` libraries.
* R. Santos, "ESP32 Web Server, Arduino IDE," Random Nerd Tutorials. <https://randomnerdtutorials.com/esp32-web-server-arduino-ide/>. The team's second prototype followed this tutorial.
