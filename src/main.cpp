#include <gpiod.h>
#include <unistd.h>
#include <fcntl.h>
#include <iostream>
#include <csignal>

#include "../include/gpio.hpp"
#include "../include/bh1750.hpp"
#include "../include/bmp280.hpp"
#include "../include/logger.hpp"
#include "../include/filedescriptor.hpp"

volatile std::sig_atomic_t stop_requested = 0;

void signal_handler(int signal){
    stop_requested = 1;
}

void setup_signals(){
    struct sigaction sa{};

    sa.sa_handler = signal_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    if(sigaction(SIGINT, &sa, nullptr) == -1) throw std::runtime_error("Failed to register SIGINT handler");

    if(sigaction(SIGTERM, &sa, nullptr) == -1) throw std::runtime_error("Failed to register SIGTERM handler");
}

int main(){
    try{
        setup_signals();
        FD fd("/dev/i2c-1");

        const unsigned int offsets[] = {17, 27, 22};
        Gpio g("/dev/gpiochip4", offsets, sizeof(offsets)/sizeof(int));

        Logger l("log.txt", "measurments.csv");

        while(!stop_requested){
            double light = bh1750::read_sensor(fd.get());
            g.set_led(0, 1);
            bmp280::BMP280Measurement m = bmp280::read_sensor(fd.get());
            g.set_led(1, 1);
            sleep(5);
            l.write_all(m.temperature, m.pressure, light);
            g.reset();
            g.set_led(2, 1);
            sleep(3);
            g.reset();
        }
    }
    catch(std::exception e){
        std::cerr << "Fatal error: " << e.what() << '\n';
        return 1;
    }
    catch(...){
        std::cerr << "Fatal error: unknown exception\n";
        return 1;
    }
    return 0;
}