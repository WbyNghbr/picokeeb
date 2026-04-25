# PicoKeeb

QMK configuration for the custom 55-key PicoKeeb board using a Waveshare RP2040-Plus module.

## Hardware summary

- MCU module: Waveshare `RP2040-Plus`
- Matrix: `5 x 11`
- Diode direction: `COL2ROW`
- Matrix columns: `GP0` to `GP10`
- Matrix rows: `GP15`, `GP14`, `GP13`, `GP12`, `GP11`
- RGB: `3` WS2812 LEDs on `GP27`

## Build

```sh
qmk compile -kb picokeeb -km default
```

## Notes

- The matrix and default legend map were generated from `netlist.txt` and `switch_map.md` in this directory.
- The RP2040-Plus is treated as Raspberry Pi Pico pin-compatible for GPIO numbering.
