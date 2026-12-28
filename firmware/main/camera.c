#include "camera.h"
#include "board_pins.h"
#include "esp_camera.h"

esp_err_t camera_init(void)
{
    camera_config_t config = {
        // Power and reset (not connected on this board)
        .pin_pwdn     = CAM_PWDN,
        .pin_reset    = CAM_RESET,

        // Clock to the sensor
        .pin_xclk     = CAM_XCLK,

        // Sensor setup bus
        .pin_sccb_sda = CAM_SIOD,
        .pin_sccb_scl = CAM_SIOC,

        // Pixel data (driver's D0-D7 are the sheet's Y2-Y9)
        .pin_d0       = CAM_Y2,
        .pin_d1       = CAM_Y3,
        .pin_d2       = CAM_Y4,
        .pin_d3       = CAM_Y5,
        .pin_d4       = CAM_Y6,
        .pin_d5       = CAM_Y7,
        .pin_d6       = CAM_Y8,
        .pin_d7       = CAM_Y9,

        // Timing signals
        .pin_vsync    = CAM_VSYNC,
        .pin_href     = CAM_HREF,
        .pin_pclk     = CAM_PCLK,

        // Clock
        .xclk_freq_hz = 20000000,
        .ledc_timer   = LEDC_TIMER_0,
        .ledc_channel = LEDC_CHANNEL_0,

        // Image
        .pixel_format = PIXFORMAT_GRAYSCALE,
        .frame_size   = FRAMESIZE_QVGA,

        // Memory
        .fb_count     = 1,
        .fb_location  = CAMERA_FB_IN_PSRAM,
        .grab_mode    = CAMERA_GRAB_WHEN_EMPTY,
    };

    return esp_camera_init(&config);
}