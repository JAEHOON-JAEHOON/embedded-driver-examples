#include "mcp3202.h"

int mcp3202_read(const spi_bus_t *bus, unsigned channel, uint16_t *code)
{
    if (channel > 1 || code == NULL) {
        return -1;
    }

    /* Leading zeros and start bit, followed by SGL, channel and MSBF. */
    const uint8_t command[] = {0x01, (uint8_t)(0xA0u | (channel << 6)), 0x00};
    uint8_t response[sizeof command];
    int status = spi_transaction(bus, command, response, sizeof command);
    if (status == 0) {
        *code = (uint16_t)(((response[1] & 0x0Fu) << 8) | response[2]);
    }
    return status;
}
