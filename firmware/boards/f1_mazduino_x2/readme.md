# f1_mazduino_x2

MazduinoWBO-X2: dual LSU controller, STM32F103RCT6, based on `f1_dual_rev1` (rusEFI lambda-x2 rev1).

Difference from `f1_dual_rev1`: each channel has its own Nernst ESR drive and LSU 4.9 bias pins, so all
ESR resistors (6.8k, 22k, 47k) and the 62k bias can be fitted on both channels without crosstalk, and the
sensor type (LSU 4.2, 4.9, 4.9 FAE, ADV) is chosen in software, as on the single-channel f0_module_v2.

| Function | Left | Right |
|---|---|---|
| LSU 4.9 bias (62k) | PB2 | PB1 |
| ESR LSU 4.9 (22k) | PB11 | PB14 |
| ESR LSU 4.2 (6.8k) | PB12 | PB15 |
| ESR LSU ADV (47k) | PB10 | PB9 |

Both channels use the same sensor type. Everything else (pins, ADC, CAN, TS signature) is as in
`f1_dual_rev1`, so the same TunerStudio ini works.

Build: `./build_wideband.sh` (with OpenBLT) from this folder.
