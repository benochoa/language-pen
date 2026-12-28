#include <stdio.h>
#include "camera.h"
#include "esp_camera.h"

void app_main(void)
{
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
    esp_camera_fb_return(fb);
}