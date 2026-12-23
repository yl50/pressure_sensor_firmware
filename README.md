# Four-Channel Force Sensor Firmware

An Arduino-style C++ demonstration of SPI acquisition for four Honeywell FMA-compatible force sensing channels, based on earlier work integrating compact force sensing into experimental instrumentation.

## Design

- Shared SPI clock and MISO, separate active-low chip-select pins.
- Extract a 14-bit measurement and the two high status bits.
- Convert counts to an illustrative 25 N span using the archived example scaling.
- Accumulate fresh, valid samples for zero-load taring and output four comma-separated readings.

## Run the portable test

```bash
g++ -std=c++11 -Wall -Wextra -Werror test_conversion.cpp -o test_conversion
./test_conversion
```

The test covers decoding, endpoint conversion and invalid status handling. It was executed on a host compiler.

## Firmware

Open pressure_reader/pressure_reader.ino in an Arduino-compatible development environment. The example uses chip selects 10, 9, 8 and 7 and a serial baud rate of 115200. Check actual board pin mapping, voltage and wiring, sensor ordering code and sensor protocol before connecting hardware. The example conversion constants are not universal for the FMA family. It assumes a two-byte measurement interface and normal status code zero; verify these assumptions for the specific part. Tare without applied force. The updated sketch has not been compiled for a specific microcontroller or tested on hardware.

## Provenance

AI-assisted portfolio adaptation of the archived four-channel sensor firmware, with checks for valid samples and fresh measurements during taring. No laboratory PCB files, recorded measurements, or FPGA control source are included.
