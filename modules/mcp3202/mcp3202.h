#ifndef PORTFOLIO_MCP3202_H
#define PORTFOLIO_MCP3202_H

#include "spi.h"

/*
 * Read an unsigned 12-bit sample from single-ended channel 0 or 1.
 * On error the output code is unchanged. The SPI callback status is returned.
 */
int mcp3202_read(const spi_bus_t *bus, unsigned channel, uint16_t *code);

#endif
