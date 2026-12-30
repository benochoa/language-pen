#ifndef BOARD_PINS_H
#define BOARD_PINS_H

// Camera pins, Freenove ESP32-S3-WROOM CAM.

#define CAM_PWDN    -1
#define CAM_RESET   -1

// Sensor setup bus (I2C-like)
#define CAM_SIOD     4
#define CAM_SIOC     5

// Clock the ESP32 sends to the sensor
#define CAM_XCLK    15

// Pixel data, one bit per pin (the driver calls Y2-Y9 D0-D7)
#define CAM_Y2      11
#define CAM_Y3       9
#define CAM_Y4       8
#define CAM_Y5      10
#define CAM_Y6      12
#define CAM_Y7      18
#define CAM_Y8      17
#define CAM_Y9      16

// Timing signals from the sensor
#define CAM_VSYNC    6   // new frame
#define CAM_HREF     7   // row data is valid
#define CAM_PCLK    13   // read one byte now

// Onboard microSD slot
#define SD_CMD      38
#define SD_CLK      39
#define SD_DATA     40

// E-paper display pins (if applicable)
#define EPD_CS     47
#define EPD_DC     2
#define EPD_RST    41
#define EPD_BUSY   42
#define EPD_CLK    14
#define EPD_DIN    21

#endif
