# WP2 write-up (draft, 150-300 words when final)

Fill in real values as each step is finished.

## Firmware overview
## Sensor configuration
## Deterministic sampling
## Windowing
## Operating modes
## References


## logs
With a 5 ms I2C timeout and schedule resynchronisation, shaking the sensor wiring produced 129 failed reads over 27 windows. The longest sampling stall fell from about 1.03 s to 7 to 11 ms, no catch-up bursts occurred, and windows containing failed reads, stalls or out-of-tolerance intervals were flagged BAD, while all others remained at a constant 1000 µs interval. Flagged windows contain repeated samples and must be excluded from datasets.