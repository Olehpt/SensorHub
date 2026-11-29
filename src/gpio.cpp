#include "../include/gpio.hpp"

#include <iostream>
#include <stdexcept>

Gpio::Gpio(const char* path, const unsigned int* offsets, size_t count){
    chip = gpiod_chip_open(path);
    if (chip == nullptr) throw std::runtime_error("Failed to open GPIO chip\n");

    gpiod_line_settings* settings = gpiod_line_settings_new();
    if (settings == nullptr) throw std::runtime_error("Failed to create settings\n");

    int i = 0;
    i = gpiod_line_settings_set_direction(settings,GPIOD_LINE_DIRECTION_OUTPUT);
    if (i == -1) throw std::runtime_error("Failed to set direction\n");

    i = gpiod_line_settings_set_output_value(settings,GPIOD_LINE_VALUE_INACTIVE);
    if (i == -1) throw std::runtime_error("Incorrect ouput value\n");

    gpiod_line_config* config = gpiod_line_config_new();
    if (config == nullptr) throw std::runtime_error("Failed to create config\n");

    pin_count = count;
    pins = offsets;
    if (offsets == nullptr || count <= 0) throw std::runtime_error("Incorrect pins offsets\n");

    i = gpiod_line_config_add_line_settings(
        config,
        offsets,
        count,
        settings
    );
    if (i == -1) throw std::runtime_error("Failed to add settings\n");

    request = gpiod_chip_request_lines(chip, nullptr, config);
    if (request == nullptr) throw std::runtime_error("Failed to create request\n");

    gpiod_line_config_free(config);
    gpiod_line_settings_free(settings);
}

Gpio::~Gpio(){
    reset();
    if(request) gpiod_line_request_release(request);
    if(chip) gpiod_chip_close(chip);
}

void Gpio::set_led(unsigned int i, bool state){
    if (i >= pin_count) throw std::runtime_error("Incorrect pin index\n");

    int e = gpiod_line_request_set_value(
        request,
        pins[i],
        state
            ? GPIOD_LINE_VALUE_ACTIVE
            : GPIOD_LINE_VALUE_INACTIVE
    );
    if (e == -1) throw std::runtime_error("Failed to set pin value\n");
}

void Gpio::reset(){
    for(size_t i = 0; i < pin_count; i++){
        try{
            set_led(i, 0);
        }
        catch (const std::exception& e){
            std::cerr << "Failed to reset pins;\n" << "Index of pin: " << i << "\n"
            << e.what();
        }
    }
}