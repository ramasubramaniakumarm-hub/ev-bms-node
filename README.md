# ev-bms-node
Embedded C implementation of a 13S EV battery monitoring and protection system featuring fault detection, hysteresis, latched fault recovery, CAN message encoding and automated testing.

A laptop demonstration of fault handling for a 13-cell series battery model.
The interesting failure case is a reset button held down while a cell voltage recovers.
The monitor remembers the trip until it receives a fresh reset after recovery.

## Run locally

With GCC or Clang and Make, run:

    make test
    make demo

Without Make, use these commands from the repository root:

    gcc -std=c11 -Wall -Wextra -Isrc src/bms.c src/can.c tests/test.c -o check
    gcc -std=c11 -Wall -Wextra -Isrc src/bms.c src/can.c src/main.c -o demo

Run ./check and ./demo (PowerShell uses .\check.exe and .\demo.exe).

## Follow one fault

The demo advances a logical clock by 10 ms per sample and prints one status frame every 100 ms.
Only cell 13 changes. At 200 ms the reading is in the hysteresis band.
At 300 ms the fault clears but the reset input is still high.
At 500 ms a new reset edge permits RUN.

| ms | Cell 13 (mV) | Reset | Active | Latched | State |
|---:|---:|---:|---:|---:|---|
|0|3700|0|0|0|RUN|
|100|4200|0|1|1|TRIPPED|
|200|4150|1|1|1|TRIPPED|
|300|4100|1|0|1|TRIPPED|
|400|4100|0|0|1|TRIPPED|
|500|4100|1|0|0|RUN|

## Code map

- [Monitor](src/bms.c) scans cell extrema, evaluates independent fault bits and applies reset logic.
- [Types](src/bms.h) define samples in mV, mA and whole degrees Celsius. Initialize Monitor to zero.
- [Codec](src/can.c) packs a classic CAN payload explicitly, avoiding struct padding.
- [Demo](src/main.c) generates synthetic samples.
- [Tests](tests/test.c) exercise boundary values, combined faults, missing input, reset edges and malformed frames.

## Status format

Local example identifier 0x321, length 8. Bytes are numbered from zero.

| Bytes | Field |
|---|---|
|0, 1|Active and latched masks respectively|
|2|Trip flag, 1 when any latched bit is set|
|3|Sequence number modulo 256|
|4–5, 6–7|Minimum and maximum cell mV respectively, unsigned little-endian|

Mask values: 1 overvoltage, 2 undervoltage, 4 overcurrent in either direction,
8 overtemperature, 16 missing sample. A null sample preserves earlier faults and
reports zero extrema. The caller must explicitly signal missing input.
The receiver checks format and consistency. It does not detect replay or dropped frames.

## Scope

Educational software only. All limits are synthetic test fixtures. No live pack,
actuator, cell balancing, physical CAN traffic, FreeRTOS execution or MCU timing
measurements are involved. Do not use this code for battery protection.
