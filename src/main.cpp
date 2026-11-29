bool read_light();
bool read_bmp280();

#include <gpiod.h>
#include <unistd.h>

#include "../include/gpio.hpp"

const unsigned int offsets[] = {17, 27, 22};

int main(){
    bool a = read_light();
    bool b = read_bmp280();
    //led test
    Gpio g("/dev/gpiochip4", offsets, sizeof(offsets)/sizeof(int));
    if (!a) g.set_led(0, 1);
    sleep(5);
    if (!b) g.set_led(2, 1);
    sleep(5);
    g.set_led(0, 0);
    g.set_led(2, 0);
    return 0;
}