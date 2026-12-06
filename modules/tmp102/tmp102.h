#ifndef TMP102_H
#define TMP102_H

#include <stddef.h>
#include <stdint.h>

/* Complete a write followed by a repeated START and a read. */
typedef int (*tmp102_write_read_fn)(void *context,
                                   uint8_t address,
                                   const uint8_t *write_data,
                                   size_t write_size,
                                   uint8_t *read_data,
                                   size_t read_size);

typedef struct {
    void *context;
    uint8_t address; /* Unshifted 7-bit address, 0x48 through 0x4B. */
    tmp102_write_read_fn write_read;
} tmp102_t;

/*
 * Read the last conversion in microdegrees Celsius. Return 0 on success,
 * -1 for invalid arguments, or the adapter error. Update output on success only.
 */
int tmp102_read_temperature(const tmp102_t *sensor,
                           int32_t *temperature_microcelsius);

#endif
