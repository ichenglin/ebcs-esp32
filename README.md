## Related Project

A more comprehensive Python-based implementation of IEEE 802.11bc, covering the complete end-to-end communication workflow, is available in a separate repository.

See [IEEE 802.11bc Python Implementation](https://github.com/ichenglin/80211bc-ebcs).

## Prerequisites

- ESP32 board with [Wi-Fi capability](#tested-boards) and USB cable
- [ESP-IDF and Tools](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/get-started/index.html#installation)
- [ESP-IDF Extension for VSCode](https://docs.espressif.com/projects/vscode-esp-idf-extension/en/latest/index.html) (Optional)

> [!NOTE]
> This project was developed and tested with **ESP-IDF v6.1.1**.
> Using this version is recommended to ensure compatibility.

## Setup Environment

In Visual Studio Code, open `View > Command Palette` (or press `Ctrl+Shift+P`),
and select `ESP-IDF: Add VS Code Configuration Folder`.
This will generate the necessary configuration files under the `.vscode/` directory.

Once the configuration files have been generated, configure the target device and flashing settings.
The following provides an example configuration:

- Device Target: `esp32c5`
- Serial Port: `/dev/ttyUSB0`
- Flash Method: `UART`

Next, open the SDK Configuration Editor (menuconfig) and configure the following parameters.
The values shown are for reference and should be adjusted as needed:

- Board Role: `Device`
- Board LED Pin: `2`
- Board Button Pin: `0`
- Board Monitor Channel: `1`
- Device Payload: `Identifier and Stations`
- Device Uplink URI: `localhost:1112`

Once the configuration is complete, the project is ready to be built and flashed onto the device.

## Tested Boards

The implementation is expected to work on all ESP32 SoCs equipped with Wi-Fi connectivity.
ESP32-H and ESP32-P series are excluded, as they do not include Wi-Fi support.

The following table lists the boards tested so far:

| SoC      | Architecture | Module / Chip    | Board                               | Wi-Fi       |
|----------|--------------|------------------|-------------------------------------|-------------|
| ESP32    | Xtensa       | ESP32-WROOM-32   | (Generic) ESP32 DevKit V1           | 2.4     GHz |
| ESP32-S3 | Xtensa       | ESP32-S3FN8      | Heltec WiFi LoRa 32          (V3)   | 2.4     GHz |
| ESP32-S3 | Xtensa       | ESP32-S3-WROOM-1 | Espressif ESP32-S3-DevKitC-1 (V1.1) | 2.4     GHz |
| ESP32-C5 | RISC-V       | ESP32-C5-WROOM-1 | Espressif ESP32-C5-DevKitC-1 (V1.2) | 2.4 / 5 GHz |
| ESP32-C6 | RISC-V       | ESP32-C6-WROOM-1 | Espressif ESP32-C6-DevKitC-1 (V1.2) | 2.4     GHz |
