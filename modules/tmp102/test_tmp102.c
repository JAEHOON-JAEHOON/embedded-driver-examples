#ifdef NDEBUG
#undef NDEBUG
#endif

#include <assert.h>

#include "tmp102.h"

struct mock_i2c {
    uint8_t expected_address;
    uint8_t high;
    uint8_t low;
    int status;
    unsigned calls;
};

static int write_read(void *context,
                      uint8_t address,
                      const uint8_t *write_data,
                      size_t write_size,
                      uint8_t *read_data,
                      size_t read_size)
{
    struct mock_i2c *bus = context;
    assert(address == bus->expected_address);
    assert(write_size == 1u && write_data[0] == 0x00u);
    assert(read_size == 2u);
    ++bus->calls;
    if (bus->status == 0) {
        read_data[0] = bus->high;
        read_data[1] = bus->low;
    }
    return bus->status;
}

static void check_temperature(uint8_t high, uint8_t low, int32_t expected)
{
    struct mock_i2c bus = { .expected_address = 0x48u, .high = high, .low = low };
    const tmp102_t sensor = {
        .context = &bus,
        .address = bus.expected_address,
        .write_read = write_read,
    };
    int32_t result = 0;
    assert(tmp102_read_temperature(&sensor, &result) == 0);
    assert(result == expected);
    assert(bus.calls == 1u);
}

static void check_errors(void)
{
    struct mock_i2c bus = { .expected_address = 0x4Bu, .status = -7 };
    tmp102_t sensor = {
        .context = &bus,
        .address = bus.expected_address,
        .write_read = write_read,
    };
    int32_t result = 123;
    assert(tmp102_read_temperature(NULL, &result) == -1);
    assert(tmp102_read_temperature(&sensor, NULL) == -1);

    sensor.address = 0x47u;
    assert(tmp102_read_temperature(&sensor, &result) == -1);
    sensor.address = 0x4Cu;
    assert(tmp102_read_temperature(&sensor, &result) == -1);
    sensor.address = bus.expected_address;
    sensor.write_read = NULL;
    assert(tmp102_read_temperature(&sensor, &result) == -1);
    assert(bus.calls == 0u);

    sensor.write_read = write_read;
    assert(tmp102_read_temperature(&sensor, &result) == -7);
    assert(result == 123);
    assert(bus.calls == 1u);
}

int main(void)
{
    check_temperature(0x19u, 0x00u, INT32_C(25000000));
    check_temperature(0x00u, 0x10u, INT32_C(62500));
    check_temperature(0xFFu, 0xF0u, -INT32_C(62500));
    check_temperature(0xC9u, 0x00u, -INT32_C(55000000));
    check_temperature(0x4Bu, 0x01u, INT32_C(150000000));
    check_temperature(0xFFu, 0xF9u, -INT32_C(62500));
    check_errors();
    return 0;
}
