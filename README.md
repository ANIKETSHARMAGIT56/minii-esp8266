# minii — Hardware

minii is a lightweight ESP32/ESP8266-powered project designed to display **text, images, and animations** on an **8×8 LED matrix**. It integrates seamlessly with Firebase for real-time control and updates.

## Hardware Overview

- **Microcontroller:** ESP32 / ESP8266 (tested with ESP32)  
- **Display:** 8×8 LED Matrix (MAX7219 driver)  
- **Connectivity:** Wi-Fi (built-in)  
- **Backend:** Firebase Realtime Database + Firebase Authentication  
- **Firmware Environment:** [PlatformIO](https://platformio.org/)

## Features

- Render **scrolling text, still images, and frame-based animations**  
- Control content in real time via Firebase  
- Adjustable brightness (0–15)  
- Support for multiple display modes (text, image, animation)  
- Optimized animation playback  

## Software Stack

- **PlatformIO** (firmware development + dependency management)  
- **ArduinoJson** (JSON parsing from Firebase)  
- **FirebaseClient (Mobizt)** (Firebase authentication + database)  
- **MD_MAX72XX** (LED matrix control)  
