#pragma once

#include <gpiod.h>
#include <unistd.h>

class Gpio{
    gpiod_chip* chip = nullptr;
    gpiod_line_request* request = nullptr;
    unsigned int pin_count = 0;
    const unsigned int* pins = nullptr;
public:
    Gpio(const char* path, const unsigned int* offsets, size_t count);
    ~Gpio();
    void set_led(unsigned int i, bool state);
    void reset();
};