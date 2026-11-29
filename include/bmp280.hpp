#pragma once

#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <cstdint>

namespace bmp280{

struct BMP280Measurement {
    double temperature;
    double pressure;
};

BMP280Measurement read_sensor(const int fd);

struct BMP280Calibration {
    uint16_t dig_T1;
    int16_t  dig_T2;
    int16_t  dig_T3;

    uint16_t dig_P1;
    int16_t  dig_P2;
    int16_t  dig_P3;
    int16_t  dig_P4;
    int16_t  dig_P5;
    int16_t  dig_P6;
    int16_t  dig_P7;
    int16_t  dig_P8;
    int16_t  dig_P9;
};

BMP280Calibration parse_calibration(const uint8_t data[24]);

BMP280Measurement compensate(uint32_t raw_temperature, uint32_t raw_pressure, const BMP280Calibration& cal);

}