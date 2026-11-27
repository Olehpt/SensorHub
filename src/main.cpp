bool read_light();
bool read_bmp280();

#include <gpiod.h>
#include <unistd.h>

int main(){
    bool light = read_light();
    bool temp_prs = read_bmp280();
    //led test
    gpiod_chip* chip = gpiod_chip_open("/dev/gpiochip4");

    gpiod_line_settings* settings = gpiod_line_settings_new();

    gpiod_line_settings_set_direction(
        settings,
        GPIOD_LINE_DIRECTION_OUTPUT
    );

    gpiod_line_settings_set_output_value(
        settings,
        GPIOD_LINE_VALUE_ACTIVE
    );

    gpiod_line_config* config = gpiod_line_config_new();

    unsigned int offset = 17;

    gpiod_line_config_add_line_settings(config, &offset, 1, settings);

    gpiod_request_config* request_config = gpiod_request_config_new();

    gpiod_line_request* request = gpiod_chip_request_lines(chip, request_config, config);

    sleep(5);

    gpiod_line_request_set_value(
    request,
    offset,
    GPIOD_LINE_VALUE_INACTIVE
    );

    gpiod_line_request_release(request);
    gpiod_chip_close(chip);
    return 0;
}