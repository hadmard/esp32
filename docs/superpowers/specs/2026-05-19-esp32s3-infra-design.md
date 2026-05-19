# ESP32-S3 Infra Design

## Goal

Create a small ESP-IDF project skeleton for an ESP32-S3 board so the control program can be edited, built, flashed, and monitored from this directory.

## Scope

The first version is intentionally narrow:

- ESP-IDF native CMake project.
- Target chip: `esp32s3`.
- Editable firmware entry point in `main/app_main.c`.
- Default SDK settings in `sdkconfig.defaults`.
- Simple app partition table in `partitions.csv`.
- Convenience scripts for target setup, build, flash, and serial monitor.
- VS Code tasks for common local commands.
- README with the normal development workflow.

The first version does not assume a specific board peripheral, motor, sensor, relay, display, Wi-Fi protocol, or web UI.

## Architecture

The project uses the standard ESP-IDF layout: a root `CMakeLists.txt`, one `main` component, and project-level configuration files. The `main` component owns the firmware entry point and contains only a minimal loop with logging, leaving control logic easy to find and replace.

Shell scripts in `scripts/` wrap common `idf.py` commands without hiding ESP-IDF itself. VS Code tasks call the same commands directly so the project remains usable from either terminal or editor.

## Files

- `CMakeLists.txt`: root ESP-IDF project declaration.
- `main/CMakeLists.txt`: registers the main component.
- `main/app_main.c`: firmware entry point and control loop placeholder.
- `sdkconfig.defaults`: default serial/log/flash settings.
- `partitions.csv`: simple app/data partition layout.
- `scripts/*.sh`: convenience command wrappers.
- `.vscode/tasks.json`: editor tasks for setup, build, flash, and monitor.
- `.gitignore`: ignores ESP-IDF generated artifacts.
- `README.md`: setup and daily workflow documentation.

## Testing And Verification

Verification is command based:

- `idf.py set-target esp32s3` should configure the target.
- `idf.py build` should compile the firmware once ESP-IDF is installed and activated.
- `idf.py flash monitor` should flash and stream logs when a board is connected.

If ESP-IDF is not installed or not activated in the shell, the project files can still be reviewed, but build verification will stop with a missing `idf.py` error.
