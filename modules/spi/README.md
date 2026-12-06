# SPI transaction helper

A C99 helper for one full-duplex transfer within one chip-select window.
It keeps chip select asserted across all bytes of a command and its response.

## Integration

Implement the callbacks in `spi_bus_t` for your platform:

- `set_cs(context, asserted)` sets the device's logical chip-select state.
  Map that state to the electrical polarity specified for the device.
  A failed assertion must leave chip select inactive.
- `exchange(context, tx, rx, len)` exchanges exactly `len` bytes
  synchronously. Leave chip select under the caller's control throughout the
  exchange. Set the clock mode, clock rate and bit order before the transaction.
- Both callbacks return zero on success. The shared `context` pointer carries
  any state the adapter needs and can be null if the callbacks support it.

Provide readable and writable buffers of at least `len` bytes. For a read with
no outgoing data, fill the transmit buffer with the device's required dummy
value. Serialize work that uses a shared physical bus around the whole
transaction.

```c
#include "spi.h"

int example_exchange(const spi_bus_t *bus, uint8_t *reply)
{
    const uint8_t request[] = {0xA5, 0x00};
    uint8_t response[sizeof request];
    int status = spi_transaction(bus, request, response, sizeof request);

    if (status == 0) {
        *reply = response[1];
    }
    return status;
}
```

The bytes above illustrate the API. The device protocol defines the actual
command and dummy values.

A failed assertion prevents clocking. After a successful assertion, the helper
attempts to release chip select even if the exchange fails. The first adapter
error is returned. Receive data may be partial on error. If release fails, the
caller should restore the adapter before attempting another transaction.

## Host tests

`test_spi.c` checks callback order, chip-select cleanup, invalid arguments,
and error priority using a fake SPI adapter. It requires no board.
