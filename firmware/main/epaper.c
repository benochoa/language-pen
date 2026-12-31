#include "epaper.h"
#include "board_pins.h"
#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "esp_log.h"
#include "esp_rom_sys.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <string.h>

#define ROW_BYTES 16
static uint8_t frame[EPD_HEIGHT * ROW_BYTES];  // 4000 bytes

// "connection" to the screen
static const char *TAG = "epaper";
static spi_device_handle_t spi;

static esp_err_t send_bytes(int dc, const uint8_t *buf, size_t len)
{
    gpio_set_level(EPD_DC, dc);
    spi_transaction_t t = {
        .length = len * 8,  // convert length to bits for ESP-IDF
        .tx_buffer = buf,
    };
    return spi_device_polling_transmit(spi, &t);
}

static esp_err_t send_cmd(uint8_t cmd){
    return send_bytes(0, &cmd, 1);
}

static esp_err_t send_data(const uint8_t *buf, size_t len){
    return send_bytes(1, buf, len);
}

static esp_err_t wait_busy(int timeout_ms){
    int waited = 0;
    vTaskDelay(pdMS_TO_TICKS(10));
    while (gpio_get_level(EPD_BUSY) == 1 && waited < timeout_ms) {
        vTaskDelay(pdMS_TO_TICKS(10));
        waited += 10;
    }
    if (waited >= timeout_ms) {
        ESP_LOGE(TAG, "BUSY still high after %d ms", waited);
        return ESP_ERR_TIMEOUT;
    }
    ESP_LOGI(TAG, "Ready after %d ms", waited);
    return ESP_OK;
}


esp_err_t epaper_init(void)
{
    // pins
    gpio_config_t out = {
        .pin_bit_mask = (1ULL << EPD_RST) | (1ULL << EPD_DC),
        .mode = GPIO_MODE_OUTPUT,
    };
    ESP_ERROR_CHECK(gpio_config(&out));

    gpio_config_t in = {
        .pin_bit_mask = 1ULL << EPD_BUSY,
        .mode = GPIO_MODE_INPUT,
    };
    ESP_ERROR_CHECK(gpio_config(&in));

    // B: SPI
    spi_bus_config_t bus = {
        .mosi_io_num = EPD_DIN,
        .miso_io_num = -1,
        .sclk_io_num = EPD_CLK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
    };
    ESP_ERROR_CHECK(spi_bus_initialize(SPI2_HOST, &bus, SPI_DMA_CH_AUTO));

    spi_device_interface_config_t dev = {
        .clock_speed_hz = 4000000,
        .mode = 0,
        .spics_io_num = EPD_CS, 
        .queue_size = 1,
    };
    ESP_ERROR_CHECK(spi_bus_add_device(SPI2_HOST, &dev, &spi));

    // C: hardware reset
    gpio_set_level(EPD_RST, 1);
    vTaskDelay(pdMS_TO_TICKS(20));
    gpio_set_level(EPD_RST, 0);
    esp_rom_delay_us(2000);
    gpio_set_level(EPD_RST, 1);
    vTaskDelay(pdMS_TO_TICKS(20));
    ESP_ERROR_CHECK(wait_busy(1000));


    // D: initialize display
    send_cmd(0x12);                                          // software reset
    ESP_ERROR_CHECK(wait_busy(1000));

    send_cmd(0x01);                                          // 250 rows
    send_data((const uint8_t[]){0xF9, 0x00, 0x00}, 3);
    send_cmd(0x11);                                          // fill direction
    send_data((const uint8_t[]){0x03}, 1);
    send_cmd(0x44);                                          // columns: bytes 0-15
    send_data((const uint8_t[]){0x00, 0x0F}, 2);
    send_cmd(0x45);                                          // rows 0-249
    send_data((const uint8_t[]){0x00, 0x00, 0xF9, 0x00}, 4);
    send_cmd(0x3C);                                          // border
    send_data((const uint8_t[]){0x05}, 1);
    send_cmd(0x21);                                          // update settings
    send_data((const uint8_t[]){0x00, 0x80}, 2);
    send_cmd(0x18);                                          // built-in temperature sensor
    send_data((const uint8_t[]){0x80}, 1);

    return wait_busy(1000);
}

esp_err_t epaper_fill(uint8_t value)
{
    // Go to the top-left corner
    send_cmd(0x4E);
    send_data((const uint8_t[]){0x00}, 1);
    send_cmd(0x4F);
    send_data((const uint8_t[]){0x00, 0x00}, 2);

    uint8_t row[16];
    for (int i = 0; i < 16; i++) {
        row[i] = value;
    }

    // Send the picture
    send_cmd(0x24);
    for (int i = 0; i < 250; i++) {
        send_data(row, 16);
    }
    send_cmd(0x22);  // choose how to refresh
    send_data((const uint8_t[]){0xF7}, 1);  // 0xF7 = full refresh
    send_cmd(0x20);  // go
    return wait_busy(5000);

}


void epaper_clear(void)
{
    memset(frame, 0xFF, sizeof(frame));    // every pixel white
}

void epaper_set_pixel(int x, int y, bool black)
{
    if (x < 0 || x >= EPD_WIDTH || y < 0 || y >= EPD_HEIGHT) {
        return;                            // off the screen, ignore it
    }
    int index = y * ROW_BYTES + x / 8;     // which byte
    uint8_t mask = 0x80 >> (x % 8);        // which bit in that byte

    if (black) {
        frame[index] &= ~mask;             // set the bit to 0
    } else {
        frame[index] |= mask;              // set the bit to 1
    }
}

esp_err_t epaper_show(void)
{
    // Go to the top-left corner
    send_cmd(0x4E);
    send_data((const uint8_t[]){0x00}, 1);
    send_cmd(0x4F);
    send_data((const uint8_t[]){0x00, 0x00}, 2);

    // Send the picture
    send_cmd(0x24);
    send_data(frame, sizeof(frame));       // the whole buffer at once

    // Refresh
    send_cmd(0x22);  // choose how to refresh
    send_data((const uint8_t[]){0xF7}, 1);  // 0xF7 = full refresh
    send_cmd(0x20);  // go
    return wait_busy(5000);
}