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

#endif /* SX1262_H */