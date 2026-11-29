#include <gpiod.h>
#include <stdexcept>
#include <unistd.h>
#include <iostream>
#include <fcntl.h>

#include "../include/gpio.hpp"
#include "../include/bh1750.hpp"
#include "../include/bmp280.hpp"
#include "../include/logger.hpp"

int main(){

    //file descriptor for i2c exists out of loop
    int fd = open("/dev/i2c-1", O_RDWR);
    if (fd == -1) throw std::runtime_error("Failed to open i2c device\n");

    //gpio controller initialization
    const unsigned int offsets[] = {17, 27, 22};
    Gpio g("/dev/gpiochip4", offsets, sizeof(offsets)/sizeof(int));

    Logger l("log.txt", "measurments.csv");
    //basic loop
    while(1){
        double light = bh1750::read_sensor(fd);
        g.set_led(0, 1);
        bmp280::BMP280Measurement m = bmp280::read_sensor(fd);
        g.set_led(1, 1);
        sleep(5);
        l.write_all(m.temperature, m.pressure, light);
        g.reset();
        g.set_led(2, 1);
        sleep(3);
        g.reset();
    }
    
    return 0;
}