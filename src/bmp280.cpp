#include "../include/bmp280.hpp"
#include <stdexcept>

//TODO

namespace bmp280{

BMP280Measurement read_sensor(const int fd){
    if (fd == -1) throw std::runtime_error("Failed to open I2C device\n");

    if (ioctl(fd, I2C_SLAVE, 0x76) == -1) throw std::runtime_error("Failed to reach bmp280\n");

    uint8_t reg = 0xD0;

    write(fd, &reg, 1);

    uint8_t id_answer = 0;

    read(fd, &id_answer, 1);
    if (id_answer != 0x58) throw std::runtime_error("Missmatched bmp280 chip id\n");

    uint8_t command[2] = {0xF4, 0x25};
    write(fd, &command, 2);
    usleep(10000);
    uint8_t data_regs[6] = {0xF7, 0xF8, 0xF9, 0xFA, 0xFB, 0xFC};
    uint8_t data[6];

    for(size_t i = 0; i < 6; i++){
        write(fd, &data_regs[i], 1);
        read(fd, &data[i], 1);
    }
    
    uint32_t raw_pressure =
        (static_cast<uint32_t>(data[0]) << 12) |
        (static_cast<uint32_t>(data[1]) << 4)  |
        (data[2] >> 4);

    uint32_t raw_temperature =
        (static_cast<uint32_t>(data[3]) << 12) |
        (static_cast<uint32_t>(data[4]) << 4)  |
        (data[5] >> 4);


    reg = 0x88;
    write(fd, &reg, 1);

    uint8_t calibration_data[24];
    read(fd, calibration_data, 24);

    BMP280Calibration calibration = parse_calibration(calibration_data);

    BMP280Measurement result = compensate(raw_temperature, raw_pressure, calibration);
    
    return result;
}

BMP280Measurement compensate(uint32_t raw_temperature, uint32_t raw_pressure, const BMP280Calibration& cal)
{
    double var1, var2;

    var1 = (static_cast<double>(raw_temperature) / 16384.0
            - static_cast<double>(cal.dig_T1) / 1024.0)
            * cal.dig_T2;

    var2 = (static_cast<double>(raw_temperature) / 131072.0
            - static_cast<double>(cal.dig_T1) / 8192.0);

    var2 = var2 * var2 * cal.dig_T3;

    double t_fine = var1 + var2;

    double temperature = t_fine / 5120.0;


    // Pressure compensation

    var1 = t_fine / 2.0 - 64000.0;

    var2 = var1 * var1 * cal.dig_P6 / 32768.0;

    var2 = var2 + var1 * cal.dig_P5 * 2.0;

    var2 = var2 / 4.0 + cal.dig_P4 * 65536.0;

    var1 = (cal.dig_P3 * var1 * var1 / 524288.0
            + cal.dig_P2 * var1) / 524288.0;

    var1 = (1.0 + var1 / 32768.0) * cal.dig_P1;

    double pressure = 0.0;

    if (var1 != 0.0) {
        pressure = 1048576.0 - raw_pressure;

        pressure = (pressure - var2 / 4096.0)
                   * 6250.0 / var1;

        var1 = cal.dig_P9 * pressure * pressure / 2147483648.0;

        var2 = pressure * cal.dig_P8 / 32768.0;

        pressure = pressure + (var1 + var2 + cal.dig_P7) / 16.0;
    }

    return {temperature, pressure};
}

BMP280Calibration parse_calibration(const uint8_t data[24])
{
    BMP280Calibration cal;

    auto read_u16 = [&](int i) -> uint16_t {
        return static_cast<uint16_t>(data[i]) |
               (static_cast<uint16_t>(data[i + 1]) << 8);
    };

    auto read_s16 = [&](int i) -> int16_t {
        return static_cast<int16_t>(read_u16(i));
    };

    cal.dig_T1 = read_u16(0);
    cal.dig_T2 = read_s16(2);
    cal.dig_T3 = read_s16(4);

    cal.dig_P1 = read_u16(6);
    cal.dig_P2 = read_s16(8);
    cal.dig_P3 = read_s16(10);
    cal.dig_P4 = read_s16(12);
    cal.dig_P5 = read_s16(14);
    cal.dig_P6 = read_s16(16);
    cal.dig_P7 = read_s16(18);
    cal.dig_P8 = read_s16(20);
    cal.dig_P9 = read_s16(22);

    return cal;
}

}