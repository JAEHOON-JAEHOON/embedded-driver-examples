# TMP102 temperature reader

A portable C99 driver for reading the last TMP102 temperature conversion over I²C. It handles the sensor’s normal and extended register formats automatically and returns an exact signed result in microdegrees Celsius. It needs no floating-point arithmetic or platform SDK.

## Connect the bus adapter

Add `tmp102.c` to your build and include `tmp102.h`. Supply a synchronous `write_read` callback that sends a combined I²C transaction. The callback writes the register pointer, issues a repeated START, reads two bytes, and ends the transfer with STOP. It returns zero on success or a nonzero transport error. Serialize access in the adapter when other callers share the bus.

Use the unshifted 7-bit address selected by the sensor’s ADD0 connection.

| ADD0 | Address |
| --- | --- |
| GND | `0x48` |
| V+ | `0x49` |
| SDA | `0x4A` |
| SCL | `0x4B` |

```c
#include <inttypes.h>
#include <stdio.h>
#include "tmp102.h"

int print_temperature(void *bus_context, tmp102_write_read_fn bus_write_read)
{
    const tmp102_t sensor = {
        .context = bus_context,
        .address = 0x48,
        .write_read = bus_write_read,
    };
    int32_t microcelsius;
    const int status = tmp102_read_temperature(&sensor, &microcelsius);
    if (status == 0) {
        printf("%" PRId32 " microdegrees Celsius\n", microcelsius);
    }
    return status;
}
```

For example, a reading of `25000000` represents 25 °C. The read reports the most recent completed conversion. Sensor configuration and conversion scheduling are left to the caller. Invalid arguments return `-1`, and transport errors are forwarded. The output is written only when the read succeeds.

## Host test

```sh
cc -std=c99 -Wall -Wextra -Werror tmp102.c test_tmp102.c -o test_tmp102
./test_tmp102
```

The test uses a mock I²C adapter to check transfer shape, signed conversion, mode detection, argument validation, and transport errors.

See the [TMP102 datasheet](https://www.ti.com/lit/ds/symlink/tmp102.pdf) for addressing, combined reads, and temperature register encoding.
