#include "sx1262.h"
#include <esp_err.h>
#include "spi.h"
#include <string.h>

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
        status->low = rx[0] >> 1 & 0x07;    // low is bit 3-1 of the status register
        status->high = (rx[0] >> 4) & 0x07; // high is bit 6-4 of the status register

        return true;
    }

    return false;
}

uint8_t sx1262_read_register(uint16_t address) {
    uint8_t tx[5] = {0x1D, (address >> 8) & 0xFF, address & 0xFF, 0x00, 0x00}; // ReadRegister command
    uint8_t rx[5] = {0};
    esp_err_t err = spi_transfer(tx, rx, sizeof(rx));

    ESP_ERROR_CHECK(err);
    if (err == ESP_OK) {

        return rx[4]; // The value read from the register is in the last byte of the response
    }

    return 0; // Return 0 on error
}

bool sx1262_write_register(uint16_t address, uint8_t value) {
    uint8_t tx[4] = {0x0D, (address >> 8) & 0xFF, address & 0xFF, value}; // WriteRegister command
    esp_err_t err = spi_transfer(tx, NULL, sizeof(tx));

    ESP_ERROR_CHECK(err);
    return err == ESP_OK;
}

bool sx1262_read_buffer(uint8_t offset, uint8_t *data, uint8_t length) {

    uint8_t tx[2 + length];
    tx[0] = 0x1E; // ReadBuffer command
    tx[1] = offset;

    // prepare an rx buffer with the same size as tx
    uint8_t rx[3 + length];

    esp_err_t err = spi_transfer(tx, rx, sizeof(rx));

    ESP_ERROR_CHECK(err);
    if (err == ESP_OK) {
        memcpy(data, &rx[3], length);
    }
    return err == ESP_OK;
}

bool sx1262_write_buffer(uint8_t offset, const uint8_t *data, uint8_t length) {
    uint8_t tx[2 + length];
    tx[0] = 0x0E; // WriteBuffer command
    tx[1] = offset;
    memcpy(&tx[2], data, length);
    esp_err_t err = spi_transfer(tx, NULL, sizeof(tx));

    ESP_ERROR_CHECK(err);
    return err == ESP_OK;
}

bool sx1262_set_sleep(bool warm_start) {
    uint8_t tx[2] = {0x84, warm_start ? 0x04 : 0x00}; // SetSleep command
    esp_err_t err = spi_transfer(tx, NULL, sizeof(tx));

    ESP_ERROR_CHECK(err);
    return err == ESP_OK;
}

bool sx1262_set_standby(bool XOSC) {
    uint8_t tx[2] = {0x80, XOSC ? 0x01 : 0x00}; // SetStandby command
    esp_err_t err = spi_transfer(tx, NULL, sizeof(tx));

    ESP_ERROR_CHECK(err);
    return err == ESP_OK;
}

bool sx1262_set_tx(uint32_t timeout) {
    timeout &= 0xFFFFFF;                                                                   // Ensure timeout is 3 bytes
    uint8_t tx[4] = {0x83, (timeout >> 16) & 0xFF, (timeout >> 8) & 0xFF, timeout & 0xFF}; // SetTx command
    esp_err_t err = spi_transfer(tx, NULL, sizeof(tx));

    ESP_ERROR_CHECK(err);
    return err == ESP_OK;
}

bool sx1262_set_rx(uint32_t timeout) {
    timeout &= 0xFFFFFF;                                                                   // Ensure timeout is 3 bytes
    uint8_t tx[4] = {0x82, (timeout >> 16) & 0xFF, (timeout >> 8) & 0xFF, timeout & 0xFF}; // SetRx command
    esp_err_t err = spi_transfer(tx, NULL, sizeof(tx));

    ESP_ERROR_CHECK(err);
    return err == ESP_OK;
}