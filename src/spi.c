#include "spi.h"

#include <stdbool.h>
#include <stdint.h>

#include "esp_check.h"

static spi_device_handle_t spi_device;
static spi_host_device_t spi_host;
static bool spi_bus_initialized;

esp_err_t spi_init(const spi_config_t *config) {
    ESP_RETURN_ON_FALSE(config != NULL, ESP_ERR_INVALID_ARG, "spi", "config is NULL");
    ESP_RETURN_ON_FALSE(config->clock_speed_hz > 0, ESP_ERR_INVALID_ARG, "spi", "clock speed must be positive");
    ESP_RETURN_ON_FALSE(config->queue_size > 0, ESP_ERR_INVALID_ARG, "spi", "queue size must be positive");
    ESP_RETURN_ON_FALSE(!spi_bus_initialized, ESP_ERR_INVALID_STATE, "spi", "SPI bus is already initialized");

    spi_bus_config_t bus_config = {
        .mosi_io_num = config->mosi_pin,
        .miso_io_num = config->miso_pin,
        .sclk_io_num = config->sclk_pin,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .data4_io_num = -1,
        .data5_io_num = -1,
        .data6_io_num = -1,
        .data7_io_num = -1,
        .max_transfer_sz = 0,
        .flags = SPICOMMON_BUSFLAG_MASTER,
        .isr_cpu_id = ESP_INTR_CPU_AFFINITY_AUTO,
        .intr_flags = 0,
    };

    esp_err_t err = spi_bus_initialize(config->host, &bus_config, SPI_DMA_CH_AUTO);
    if (err != ESP_OK) {
        return err;
    }
    spi_bus_initialized = true;
    spi_host = config->host;

    spi_device_interface_config_t device_config = {
        .command_bits = 0,
        .address_bits = 0,
        .dummy_bits = 0,
        .mode = 0,
        .duty_cycle_pos = 128,
        .cs_ena_pretrans = 0,
        .cs_ena_posttrans = 0,
        .clock_speed_hz = config->clock_speed_hz,
        .input_delay_ns = 0,
        .spics_io_num = config->cs_pin,
        .flags = 0,
        .queue_size = config->queue_size,
        .pre_cb = NULL,
        .post_cb = NULL,
    };

    err = spi_bus_add_device(config->host, &device_config, &spi_device);
    if (err != ESP_OK) {
        spi_bus_free(config->host);
        spi_bus_initialized = false;
        return err;
    }

    return ESP_OK;
}

esp_err_t spi_transfer(const uint8_t *tx, uint8_t *rx, size_t length) {
    ESP_RETURN_ON_FALSE(spi_device != NULL, ESP_ERR_INVALID_STATE, "spi", "SPI device is not initialized");
    ESP_RETURN_ON_FALSE(tx != NULL && length > 0, ESP_ERR_INVALID_ARG, "spi", "tx and length are required");
    ESP_RETURN_ON_FALSE(length <= SIZE_MAX / 8, ESP_ERR_INVALID_SIZE, "spi", "transfer length is too large");

    spi_transaction_t transaction = {
        .flags = 0,
        .cmd = 0,
        .addr = 0,
        .length = length * 8,
        .rxlength = rx != NULL ? length * 8 : 0,
        .user = NULL,
        .tx_buffer = tx,
        .rx_buffer = rx,
    };

    return spi_device_polling_transmit(spi_device, &transaction);
}

esp_err_t spi_deinit(void) {
    ESP_RETURN_ON_FALSE(spi_bus_initialized, ESP_ERR_INVALID_STATE, "spi", "SPI bus is not initialized");

    esp_err_t err = spi_bus_remove_device(spi_device);
    if (err != ESP_OK) {
        return err;
    }

    spi_device = NULL;
    err = spi_bus_free(spi_host);
    if (err == ESP_OK) {
        spi_bus_initialized = false;
    }
    return err;
}
