#include "../include/bh1750.hpp"

#include <fcntl.h>
#include <stdexcept>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <cstdint>

namespace bh1750{

double read_sensor(const int fd){
    if (fd == -1) throw std::runtime_error("Failed to open I2C device\n");

    if (ioctl(fd, I2C_SLAVE, 0x23) == -1) throw std::runtime_error("Failed to get to bh1750\n");

    uint8_t command = 0x20;

    ssize_t bytesWritten = write(fd, &command, 1);

    if (bytesWritten != 1) throw std::runtime_error("Failed to send command to bh1750\n");
    usleep(200000);

    uint8_t data[2];
    ssize_t bytesRead = read(fd, data, 2);

    if (bytesRead != 2) throw std::runtime_error("Failed to get measurments from bh1750\n");

    uint16_t raw = (static_cast<uint16_t>(data[0]) << 8) | data[1];
    double lux = raw / 1.2;

    return lux;
}

}