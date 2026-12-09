# SensorHub

SensorHub is an embedded application designed to collect data from various sensors connected to a Raspberry Pi 5. It provides periodic sensor readings, data logging, and basic led indication.

## Hardware

The current implementation targets Raspberry Pi 5 and supports the following sensors:

| Component | Interface | Measurements |
|---|---|---|
| BMP280 | I2C | Temperature and atmospheric pressure |
| BH1750 | I2C | Ambient light intensity |
| LEDs | GPIO | Status indication |

Examples of hardware scheme provided in `/img`.

## Requirements

- C++ compiler
- CMake
- Linux development headers
- `libgpiod` development package
- Enabled and properly configured I2C and GPIO interfaces

The target system must provide the corresponding kernel drivers and device interfaces.

## Building the application
To build the application natively on a compatible Linux system:
```bash
cmake -S . -B build
cmake --build build
```
For cross-compilation, an AArch64 toolchain and the appropriate target sysroot are required.

## Deployment

The application is intended to run on Raspberry Pi 5 using a Buildroot-based Linux image. Such image provided in releases, bundled with application & all requirements for running & testing it.

Repository includes a root filesystem overlay containing additional scripts & files used to:

- Start the SensorHub application automatically during system startup.
- Configure network connectivity.
- Synchronize system time using NTP.

**Wi-Fi configuration:** the current release requires manual configuration of `/etc/wpa_supplicant.conf` with the appropriate network credentials. It is recommended to configure this file directly on the running device using a terminal or an Ethernet connection with SSH.

## Usage
Current release creates temporary files in `/var/lin/sensorhub/.`, which includes:
- `log.txt` --- log file.
- `measurements.csv` --- .csv file for storing sensors data

You can configure some of options by editing `init.d` scripts or source code.

## SensorHubServer
https://github.com/Olehpt/SensorHubServer.git

Release 1.0.1 uses demo server application, which allow users recieve access to sensors measurmenst & log file, within local network.
It works as a separate service, which reads data from .csv file & return it as a json.
