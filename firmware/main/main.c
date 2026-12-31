#include <stdio.h>
#include "camera.h"
#include "esp_camera.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "epaper.h"

static void dump_frame(const camera_fb_t *fb)
{
    printf("FRAME_START %zu %zu\n", fb->width, fb->height);
    for (size_t y=0; y<fb->height; y++) {  // pick row
        for (size_t x = 0; x < fb->width; x++) { // go across the row
            printf("%02x", fb->buf[y * fb->width + x]);  // picks a pixel from the frame buffer. printed as a number in hex 2 characters wide.
        }
        printf("\n");
        vTaskDelay(1);
    }
    printf("FRAME_END\n");
}

void app_main(void)
{
    ESP_ERROR_CHECK(epaper_init());
    epaper_clear();

    // top and bottom edges
    for (int x = 0; x < EPD_WIDTH; x++) {
        epaper_set_pixel(x, 0, true);
        epaper_set_pixel(x, EPD_HEIGHT - 1, true);
    }

    // left and right edges
    for (int y = 0; y < EPD_HEIGHT; y++) {
        epaper_set_pixel(0, y, true);
        epaper_set_pixel(EPD_WIDTH - 1, y, true);
    }
    esp_err_t err = camera_init();
    if (err != ESP_OK) {
        printf("Camera initialization failed: %s (0x%x)\n", esp_err_to_name(err), err);
        return;
    }

    // 20 x 20 black square near (0, 0)
    for (int y = 10; y < 30; y++) {
        for (int x = 10; x < 30; x++) {
            epaper_set_pixel(x, y, true);
        }
    }

    ESP_ERROR_CHECK(epaper_show());
    return;
}