#include "tmp102.h"

int tmp102_read_temperature(const tmp102_t *sensor,
                           int32_t *temperature_microcelsius)
{
    if (sensor == NULL || sensor->write_read == NULL ||
        temperature_microcelsius == NULL ||
        sensor->address < 0x48u || sensor->address > 0x4Bu) {
        return -1;
    }

    const uint8_t pointer = 0x00u;
    uint8_t data[2];
    const int status = sensor->write_read(sensor->context, sensor->address,
                                         &pointer, sizeof pointer,
                                         data, sizeof data);
    if (status != 0) {
        return status;
    }

    /* Temperature data is left-aligned; the low bit marks extended mode. */
    const unsigned bits = (data[1] & 1u) != 0u ? 13u : 12u;
    const uint16_t raw = (uint16_t)(((uint16_t)data[0] << 8u) | data[1]);
    int32_t code = raw >> (16u - bits);
    if (code >= (INT32_C(1) << (bits - 1u))) {
        code -= INT32_C(1) << bits;
    }

    *temperature_microcelsius = code * INT32_C(62500);
    return 0;
}
