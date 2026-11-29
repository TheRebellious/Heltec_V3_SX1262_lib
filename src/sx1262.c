#include "sx1262.h"
#include <esp_err.h>
#include "spi.h"

// Heltec WiFi LoRa 32 V3 onboard SX1262 SPI wiring.
static const spi_config_t sx1262_spi_config = {
    .host = SPI2_HOST,
    .sclk_pin = GPIO_NUM_9,
    .mosi_pin = GPIO_NUM_10,
    .miso_pin = GPIO_NUM_11,
    .cs_pin = GPIO_NUM_8,
    .clock_speed_hz = 8 * 1000 * 1000,
    .queue_size = 4,
};

bool sx1262_init() {
    esp_err_t err = spi_init(&sx1262_spi_config);
    ESP_ERROR_CHECK(err);
    return err == ESP_OK;
}

bool sx1262_deinit() {
    esp_err_t err = spi_deinit();
    ESP_ERROR_CHECK(err);
    return err == ESP_OK;
}

bool sx1262_get_status(pair_t *status) {
    uint8_t tx[1] = {0xC0}; // GetStatus command
    uint8_t rx[2] = {0};
    esp_err_t err = spi_transfer(tx, rx, sizeof(rx));
    
    ESP_ERROR_CHECK(err);
    if (err == ESP_OK) {
        if (rx[0] == 0x00 && rx[1] == 0x00) {
            // If both bytes are zero, the SX1262 is not responding.
            return false;
        }
        status->low = rx[0] >> 1 & 0x07; // low is bit 3-1 of the status register
        status->high = (rx[0] >> 4) & 0x07; // high is bit 6-4 of the status register

        return true;
    }
    
    return false;
}