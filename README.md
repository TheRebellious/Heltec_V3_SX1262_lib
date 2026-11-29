# Heltec V3 SX1262 Library

A small ESP-IDF component for communicating with the Heltec WiFi LoRa 32 V3's
onboard SX1262 over SPI. It exposes a basic SX1262 command API and a reusable
SPI transport. The component is a Git submodule of the gateway project.

## Hardware setup

The SX1262 driver uses SPI2 with these board connections:

| Signal | GPIO |
| --- | ---: |
| SCLK | 9 |
| MOSI | 10 |
| MISO | 11 |
| NSS / chip select | 8 |

The radio SPI clock is configured to 8 MHz, mode 0, with a transaction queue
size of four. These values are in `src/sx1262.c`.

## Use from an ESP-IDF component

Include the public header and initialize the driver before issuing commands:

```c
#include "sx1262.h"

if (!sx1262_init()) {
    // Handle initialization failure.
}

pair_t status;
if (sx1262_get_status(&status)) {
    // status.low and status.high contain the decoded status fields.
}

sx1262_deinit();
```

The parent project's `CMakeLists.txt` adds this component to
`EXTRA_COMPONENT_DIRS`. The library's component declares its ESP-IDF `driver`
dependency. Applications using the SPI transport directly can include
`spi.h` and supply an `spi_config_t` to `spi_init()`.

## Available commands

The `sx1262.h` API currently includes:

| Function | Operation |
| --- | --- |
| `sx1262_init()` / `sx1262_deinit()` | Set up or release the SPI device and bus |
| `sx1262_get_status()` | Read and decode the radio status |
| `sx1262_set_sleep()` / `sx1262_set_standby()` | Enter sleep or standby mode |
| `sx1262_set_tx()` / `sx1262_set_rx()` | Start transmit or receive with a timeout |
| `sx1262_read_register()` / `sx1262_write_register()` | Read or write one register byte |
| `sx1262_read_buffer()` / `sx1262_write_buffer()` | Read or write radio buffer bytes |

The TX and RX timeout argument is a 24-bit value in SX1262 timeout ticks
(15.625 microseconds per tick); zero selects an infinite timeout. Values are
truncated to 24 bits by the driver.

## SPI transport

`spi_init()` accepts the SPI host, clock/MOSI/MISO/chip-select pins, clock rate,
and queue size. `spi_transfer()` sends a complete command frame in one
chip-select-delimited transaction; the caller supplies the opcode and any
command-specific address or dummy bytes. Pass `NULL` for the receive buffer on
write-only operations. `spi_deinit()` removes the device and releases the bus.

## Scope

This is a low-level command layer, not a complete LoRa modem setup. It does not
currently provide frequency or modulation configuration, IRQ/DIO handling,
packet framing, or a transmit/receive application. Check the SX1262 datasheet
when adding commands or interpreting status and register values.
