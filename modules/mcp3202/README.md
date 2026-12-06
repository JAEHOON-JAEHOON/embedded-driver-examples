# MCP3202 ADC driver

Read a 12-bit sample from either single-ended channel of the MCP3202 ADC.
This C99 module uses the repository's [SPI transaction helper](../spi/README.md).

## Integration

Connect SCLK, DIN (host MOSI), DOUT (host MISO), CS, power, and ground according
to the datasheet. Configure the adapter for 8-bit, MSB-first transfers in SPI
mode 0 or 3. Use an active-low chip select and hold it low across all three
bytes. Choose a clock rate within the device's limits at the supply voltage.

```c
#include "mcp3202.h"

int read_channel_one(const spi_bus_t *bus, uint16_t *sample)
{
    return mcp3202_read(bus, 1, sample);
}
```

On success the output is a raw code from 0 to 4095. Channel values 0 and 1
select CH0 and CH1. Invalid arguments return -1. Adapter errors are propagated,
and the destination is written only on success.

| Channel | Transmitted bytes |
|---------|-------------------|
| 0 | `01 A0 00` |
| 1 | `01 E0 00` |

The high four result bits occupy the low nibble of the second received byte.
The third received byte holds the other eight result bits.

## Host tests

`test_mcp3202.c` verifies both command sequences, result extraction, boundary
codes, and preservation of the output on transfer and release failures.
The fake transport checks that one chip-select window encloses all three bytes.

See the [MCP3202 datasheet, sections 5 and 6.1](https://www.microchip.com/content/dam/mchp/documents/APID/ProductDocuments/DataSheets/21034F.pdf#page=17)
for the command fields and SPI timing. Use the supply and timing specifications
in the datasheet when integrating an actual board.
