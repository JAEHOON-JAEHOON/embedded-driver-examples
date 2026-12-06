#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>

#include "spi.h"

typedef struct {
    unsigned step;
    int select_error;
    int exchange_error;
    int release_error;
} mock_spi_t;

static int select_chip(void *context, bool asserted)
{
    mock_spi_t *mock = context;
    if (asserted) {
        assert(mock->step == 0);
        mock->step = 1;
        return mock->select_error;
    }
    assert(mock->step == 2);
    mock->step = 3;
    return mock->release_error;
}

static int exchange(void *context, const uint8_t *tx, uint8_t *rx, size_t len)
{
    mock_spi_t *mock = context;
    assert(mock->step == 1);
    mock->step = 2;
    assert(len == 2);
    assert(tx[0] == 0x18 && tx[1] == 0x42);
    rx[0] = 0xAA;
    rx[1] = 0x55;
    return mock->exchange_error;
}

int main(void)
{
    mock_spi_t mock = {0};
    const spi_bus_t bus = {&mock, select_chip, exchange};
    const spi_bus_t incomplete = {&mock, select_chip, NULL};
    const uint8_t tx[] = {0x18, 0x42};
    uint8_t rx[2] = {0};

    assert(spi_transaction(NULL, tx, rx, sizeof tx) == -1);
    assert(spi_transaction(&incomplete, tx, rx, sizeof tx) == -1);
    assert(spi_transaction(&bus, NULL, rx, sizeof tx) == -1);
    assert(spi_transaction(&bus, tx, NULL, sizeof tx) == -1);
    assert(spi_transaction(&bus, tx, rx, 0) == -1);
    assert(mock.step == 0);

    assert(spi_transaction(&bus, tx, rx, sizeof tx) == 0);
    assert(mock.step == 3);
    assert(rx[0] == 0xAA && rx[1] == 0x55);

    mock = (mock_spi_t){.select_error = -2};
    assert(spi_transaction(&bus, tx, rx, sizeof tx) == -2);
    assert(mock.step == 1);

    mock = (mock_spi_t){.exchange_error = -3, .release_error = -4};
    assert(spi_transaction(&bus, tx, rx, sizeof tx) == -3);
    assert(mock.step == 3);

    mock = (mock_spi_t){.release_error = -4};
    assert(spi_transaction(&bus, tx, rx, sizeof tx) == -4);
    assert(mock.step == 3);
    return 0;
}
