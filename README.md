# ESP32 IoT Project

A simple IoT project built with an ESP32, C++, and the Arduino framework. It uses a web server to interact with the ESP32 through a browser.

## Features

- Control an LED through a web interface.
- Create an ESP32 Wi-Fi access point.
- Scan and display nearby Wi-Fi networks.
- Adjust the LED blinking interval through a webpage.

## Technologies

- ESP32
- C++
- Arduino Framework
- PlatformIO

## Project Structure

```text
ESP Project/
├── include/
├── lib/
├── src/
│   ├── main.cpp
│   └── assignment.cpp
├── test/
└── platformio.ini
```

## Setup

1. Install [Visual Studio Code](https://code.visualstudio.com/).
2. Install the PlatformIO IDE extension.
3. Open the `ESP Project` folder in PlatformIO.
4. Connect your ESP32 board.
5. Build and upload the selected implementation.
6. Open the Serial Monitor to view connection information.

**Note:** `main.cpp` and `assignment.cpp` are separate implementations. Select one for compilation because both define the Arduino `setup()` and `loop()` functions.
