#ifndef SX1262_SPI_H
#define SX1262_SPI_H

#include <stddef.h>
#include <stdint.h>

#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "esp_err.h"

/** Configuration for the SPI connection to an SX1262 radio. */
typedef struct {
    spi_host_device_t host; /**< ESP-IDF SPI host to use, such as SPI2_HOST. */
    gpio_num_t sclk_pin;    /**< SPI clock pin. */
    gpio_num_t mosi_pin;    /**< SPI controller-to-radio data pin. */
    gpio_num_t miso_pin;    /**< SPI radio-to-controller data pin. */
    gpio_num_t cs_pin;      /**< Radio NSS pin; controlled by the SPI driver. */
    int clock_speed_hz;     /**< SPI clock rate. SX1262 supports up to 16 MHz. */
    int queue_size;         /**< Maximum number of queued SPI transactions. */
} spi_config_t;

/**
 * Initialize the SPI bus and attach the SX1262 as an SPI mode 0 device.
 *
 * @param config Bus pins, host, clock speed, and transaction queue size.
 * @return ESP_OK on success, or an ESP-IDF error code.
 */
esp_err_t spi_init(const spi_config_t *config);

/**
 * Transfer bytes to and optionally from the SX1262 in one NSS-delimited transaction.
 *
 * The caller supplies the complete SX1262 command frame, including opcode and any
 * dummy bytes required by that command. Set rx to NULL for a write-only transfer.
 *
 * @param tx Bytes to transmit; must not be NULL.
 * @param rx Receive buffer, or NULL to ignore received bytes.
 * @param length Number of bytes in the transfer; must be greater than zero.
 * @return ESP_OK on success, or an ESP-IDF error code.
 */
esp_err_t spi_transfer(const uint8_t *tx, uint8_t *rx, size_t length);

/** Remove the SX1262 SPI device and release its SPI bus. */
esp_err_t spi_deinit(void);

#endif /* SX1262_SPI_H */
