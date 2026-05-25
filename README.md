# ESP32-S3 Control Firmware

This is a small ESP-IDF project skeleton for editing, building, flashing, and monitoring control firmware on an ESP32-S3 board.

## Source Layout

- `main/app_main.c` - firmware entry point and the first place to edit control logic.
- `sdkconfig.defaults` - default ESP-IDF settings for this project.
- `partitions.csv` - flash partition layout.
- `scripts/` - convenience wrappers around common `idf.py` commands.
- `.vscode/tasks.json` - VS Code tasks for setup, build, flash, and monitor.

## Prerequisites

Install ESP-IDF and activate it in the shell before building.

On macOS, a typical ESP-IDF session looks like this:

```sh
cd ~/esp/esp-idf
./install.sh esp32s3
. ./export.sh
```

Then return to this project:

```sh
cd /Users/yifei/Desktop/esp32
```

Check that ESP-IDF is active:

```sh
command -v idf.py
```

## Daily Workflow

Set the chip target once:

```sh
./scripts/set-target.sh
```

Build firmware:

```sh
./scripts/build.sh
```

Flash firmware:

```sh
./scripts/flash.sh
```

Flash to a known serial port:

```sh
./scripts/flash.sh /dev/cu.usbmodemXXXX
```

Monitor logs:

```sh
./scripts/monitor.sh
```

Exit the ESP-IDF monitor with `Ctrl+]`.

## BLE LED Protocol

The firmware advertises as `ESP32S3-Ctrl` and exposes one writable BLE characteristic:

- Service: `12345678-1234-5678-1234-56789abcdef0`
- Write characteristic: `12345678-1234-5678-1234-56789abcdef1`

The mobile app writes UTF-8 commands:

| Command | Behavior |
| ------- | -------- |
| `UV:ON` / `UV:OFF` | Set the UV light GPIO output |
| `WHITE:ON` / `WHITE:OFF` | Set the white light GPIO output |
| `BOARD:ON` / `BOARD:OFF` | Show/clear a blue board LED state |

Set the UV and white light GPIO numbers in `main/output_control.c` once the hardware pins are confirmed. The YD-ESP32-S3 onboard WS2812 LED is driven through the ESP-IDF `led_strip` RMT driver on GPIO48. It is not controlled by directly setting a GPIO level. The BLE characteristic also accepts the earlier debug payloads: one byte for off/on, or three bytes for raw RGB on the onboard WS2812.

## Editing The Control Program

Start in `main/app_main.c` for startup behavior, `main/ble_server.c` for Bluetooth commands, and `main/led_control.c` for WS2812 output.

## Useful ESP-IDF Commands

```sh
idf.py menuconfig
idf.py build
idf.py flash monitor
idf.py fullclean
```
