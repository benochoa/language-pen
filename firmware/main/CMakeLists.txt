# Component-level file: describes the "main" component.
idf_component_register(SRCS "main.c" "camera.c" "epaper.c"
                       INCLUDE_DIRS "."
                       PRIV_REQUIRES esp_psram esp32-camera
                                     esp_driver_gpio esp_driver_spi esp_timer)
