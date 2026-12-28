# Arduino experiments

- [Rotary encoder](rotary_encoder/rotary_encoder.ino) is a standalone Arduino sketch. Open it in the Arduino IDE and check the pin assignments against your wiring.
- [UART projects](uart/src) include UART, LED and IoT sketches. The [PlatformIO configuration](uart/platformio.ini) defines `uno` and `esp32dev` environments. Select the appropriate sketch and board before building.
- [IoT notes](IoT) include a flow diagram and a spreadsheet.

Use the [Dockerfile](Dockerfile) and [Compose configuration](docker-compose.yml) to inspect the development environment.
