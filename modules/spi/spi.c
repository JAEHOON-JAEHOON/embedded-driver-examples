#include "spi.h"

int spi_transaction(const spi_bus_t *bus, const uint8_t *tx, uint8_t *rx, size_t len)
{
    if (bus == NULL || bus->set_cs == NULL || bus->exchange == NULL ||
        tx == NULL || rx == NULL || len == 0) {
        return -1;
    }

    int status = bus->set_cs(bus->context, true);
    if (status != 0) {
        return status;
    }

    status = bus->exchange(bus->context, tx, rx, len);
    int release_status = bus->set_cs(bus->context, false);
    return status != 0 ? status : release_status;
}
