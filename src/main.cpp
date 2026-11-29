#include <gpiod.h>
#include <unistd.h>
#include <iostream>
#include <fcntl.h>

#include "../include/gpio.hpp"
#include "../include/bh1750.hpp"
#include "../include/bmp280.hpp"


const unsigned int offsets[] = {17, 27, 22};

int main(){
    int fd = open("/dev/i2c-1", O_RDWR);
    double val = bh1750::read_sensor(fd);
    bmp280::BMP280Measurement m = bmp280::read_sensor(fd);
    std::cout << val << " lux\n";
    std::cout << m.temperature << " C; " << m.pressure << " Pa\n";
    //led test
    Gpio g("/dev/gpiochip4", offsets, sizeof(offsets)/sizeof(int));
    
    return 0;
}