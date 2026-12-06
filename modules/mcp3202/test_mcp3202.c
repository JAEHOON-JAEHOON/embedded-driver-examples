#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>

#include "mcp3202.h"

typedef struct {
    unsigned step;
    uint8_t expected_cmd;
    uint8_t high_byte;
    uint8_t low_byte;
    int exchange_error;
    int release_error;
} mock_adc_t;

static int select_chip(void *context, bool asserted)
{
    mock_adc_t *mock = context;
    assert(mock->step == (asserted ? 0u : 2u));
    ++mock->step;
    return asserted ? 0 : mock->release_error;
}

static int exchange(void *context, const uint8_t *tx, uint8_t *rx, size_t len)
{
    mock_adc_t *mock = context;
    assert(mock->step == 1);
    ++mock->step;
    assert(len == 3);
    assert(tx[0] == 0x01 && tx[1] == mock->expected_cmd && tx[2] == 0);
    rx[0] = 0xFF;
    rx[1] = mock->high_byte;
    rx[2] = mock->low_byte;
    return mock->exchange_error;
}

int main(void)
{
    mock_adc_t mock = {.expected_cmd = 0xA0, .high_byte = 0xEA, .low_byte = 0x5B};
    const spi_bus_t bus = {&mock, select_chip, exchange};
    uint16_t code = 0xFFFF;

    assert(mcp3202_read(&bus, 2, &code) == -1);
    assert(mcp3202_read(&bus, 0, NULL) == -1);
    assert(mcp3202_read(NULL, 0, &code) == -1);
    assert(mock.step == 0 && code == 0xFFFF);

    assert(mcp3202_read(&bus, 0, &code) == 0);
    assert(mock.step == 3 && code == 0xA5B);

    mock = (mock_adc_t){.expected_cmd = 0xE0, .high_byte = 0x0F, .low_byte = 0xFF};
    assert(mcp3202_read(&bus, 1, &code) == 0);
    assert(mock.step == 3 && code == 4095);

    mock = (mock_adc_t){.expected_cmd = 0xA0, .high_byte = 0xE0};
    assert(mcp3202_read(&bus, 0, &code) == 0);
    assert(mock.step == 3 && code == 0);

    mock = (mock_adc_t){.expected_cmd = 0xA0, .exchange_error = -2};
    code = 0xBEEF;
    assert(mcp3202_read(&bus, 0, &code) == -2);
    assert(mock.step == 3 && code == 0xBEEF);

    mock = (mock_adc_t){.expected_cmd = 0xE0, .release_error = -3};
    assert(mcp3202_read(&bus, 1, &code) == -3);
    assert(mock.step == 3 && code == 0xBEEF);
    return 0;
}
