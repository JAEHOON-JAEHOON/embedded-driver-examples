#ifndef PORTFOLIO_SPI_H
#define PORTFOLIO_SPI_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    void *context;
    int (*set_cs)(void *context, bool asserted);
    int (*exchange)(void *context, const uint8_t *tx, uint8_t *rx, size_t len);
} spi_bus_t;

/*
 * Exchange len bytes while chip select is asserted. Both buffers are required.
 * Returns 0 on success, -1 for an invalid argument, or an adapter error.
 * The caller must serialize transactions that share a physical bus.
 */
int spi_transaction(const spi_bus_t *bus, const uint8_t *tx, uint8_t *rx, size_t len);

#endif
