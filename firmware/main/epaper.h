#ifndef EPAPER_H
#define EPAPER_H

#include "board_pins.h"
#include "esp_err.h"

#include <stdint.h>
#include "esp_err.h"

esp_err_t epaper_init(void);
esp_err_t epaper_fill(uint8_t value);   // 0x00 = black, 0xFF = white

#endif