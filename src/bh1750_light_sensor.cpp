#include <iostream>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <cstdint>

//TODO

bool read_light(){
    int fd = open("/dev/i2c-1", O_RDWR);

    if (fd < 0)
    {
        std::cerr << "Failed to open I2C device\n";
        return 1;
    }

    std::cout << "I2C device opened successfully!\n";

    if (ioctl(fd, I2C_SLAVE, 0x23) < 0)
    {
        std::cerr << "Failed to select I2C device\n";
        close(fd);
        return 1;
    }

    std::cout << "BH1750 selected successfully!\n";

    uint8_t command = 0x10;

    ssize_t bytesWritten = write(fd, &command, 1);

    if (bytesWritten != 1)
    {
        std::cerr << "Failed to send command\n";
        close(fd);
        return 1;
    }

    std::cout << "Command sent successfully!\n";

    // Wait for measurement
    usleep(180000);

    // Read sensor data
    uint8_t data[2];

    ssize_t bytesRead = read(fd, data, 2);

    if (bytesRead != 2)
    {
        std::cerr << "Failed to read sensor data\n";
        close(fd);
        return 1;
    }

    std::cout << "Data received!\n";

    std::cout << "Byte 0: "
          << static_cast<int>(data[0]) << '\n';

    std::cout << "Byte 1: "
          << static_cast<int>(data[1]) << '\n';

    uint16_t raw =
    (static_cast<uint16_t>(data[0]) << 8) | data[1];
    double lux = raw / 1.2;

    std::cout << "Raw value: " << raw << '\n';
    std::cout << "Illuminance: " << lux << " lux\n";
    
    close(fd);
    return 0;
}