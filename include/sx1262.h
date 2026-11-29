#ifndef SX1262_H
#define SX1262_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint8_t low;
    uint8_t high;
} pair_t;



bool sx1262_init();

bool sx1262_deinit();

// Get the status of the SX1262. Returns a pair of shorts representing the low and high bytes of the status register.
bool sx1262_get_status(pair_t *status);

bool sx1262_set_sleep(bool warm_start);

bool sx1262_set_standby(bool XOSC);

uint8_t sx1262_read_register(uint16_t address);

bool sx1262_write_register(uint16_t address, uint8_t value);

bool sx1262_write_buffer(uint8_t offset, const uint8_t *data, uint8_t length);

bool sx1262_read_buffer(uint8_t offset, uint8_t *data, uint8_t length);

// set timeout to 0 for infinite timeout, timeout duration can be calculated as timeout * 15.625us
bool sx1262_set_tx(uint32_t timeout);

bool sx1262_set_rx(uint32_t timeout);




#endif /* SX1262_H */