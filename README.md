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

## Editing The Control Program

Start in `main/app_main.c`.

The current firmware logs startup information and prints a heartbeat once per second. Replace the heartbeat loop with your board control logic, or split logic into additional files/components as the program grows.

## Useful ESP-IDF Commands

```sh
idf.py menuconfig
idf.py build
idf.py flash monitor
idf.py fullclean
```
