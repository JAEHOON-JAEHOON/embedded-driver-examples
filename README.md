# Embedded Driver Examples

Three small C modules for embedded systems. The examples separate device
protocols from GPIO and bus implementations so the same code can run against
a board adapter or a simulated bus.

| Module | What it demonstrates |
| --- | --- |
| [SPI transaction](modules/spi/) | Chip-select lifetime, full-duplex transfers, and cleanup after a failed transfer |
| [TMP102 temperature sensor](modules/tmp102/) | I²C register access and signed, fixed-point temperature decoding |
| [MCP3202 ADC](modules/mcp3202/) | Channel selection, SPI command framing, and 12-bit sample extraction |

## Build and test

Use CMake 3.20 or newer and a C compiler. Run these commands from the repository
root.

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
~~~

The tests use fake bus adapters to check bytes on the wire, decoded values, and
error handling. They run without hardware. Electrical timing and board
integration require validation on the target.

## Use a driver

Start with the module README for the callback contract and a minimal usage
example. Implement the callbacks with your board's bus API. The application
owns pin configuration, clock settings, and synchronization for shared buses.
The MCP3202 driver uses the SPI transaction module. The temperature driver
uses a separate I²C adapter.
