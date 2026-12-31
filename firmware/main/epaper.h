#ifndef EPAPER_H
#define EPAPER_H

#include "board_pins.h"
#include "esp_err.h"

#include <stdint.h>
#include <stdbool.h>

#define EPD_WIDTH   122
#define EPD_HEIGHT  250

void epaper_clear(void);
void epaper_set_pixel(int x, int y, bool black);

esp_err_t epaper_show(void);
esp_err_t epaper_init(void);
esp_err_t epaper_fill(uint8_t value);   // 0x00 = black, 0xFF = white

#endif