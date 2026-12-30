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
    ESP_ERROR_CHECK(epaper_fill(0x00));      // black
    vTaskDelay(pdMS_TO_TICKS(3000));
    ESP_ERROR_CHECK(epaper_fill(0xFF));      // white
    return;

    esp_err_t err = camera_init();
    if (err != ESP_OK) {
        printf("Camera initialization failed: %s (0x%x)\n", esp_err_to_name(err), err);
        return;
    }

    camera_fb_t *fb = esp_camera_fb_get();  // *fb is a pointer that holds the address of the captured frame buffer
    if (fb == NULL){
        printf("Failed to get camera frame buffer\n");
        return;
    }

    printf("Got a frame: %zu x %zu, %zu bytes\n", fb->width, fb->height, fb->len);
    dump_frame(fb);
    esp_camera_fb_return(fb);
}