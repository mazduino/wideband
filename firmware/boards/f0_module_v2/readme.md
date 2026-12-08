Firmware for the rusEFI-Wideband v2.0 F0 module (STM32F042K6Tx), a hardware revision of the
f0_module board.

Unlike f0_module, this board has three separate Nernst ESR injection drivers, one per supported
sensor type (same pattern as f1_rev2/f1_rev3):

| Sensor            | Pin | AC injection resistor |
|-------------------|-----|------------------------|
| LSU4.9, LSU4.9 FAE | PB7 | 22k                    |
| LSU4.2            | PB3 | 6.8k                   |
| LSU ADV           | PB4 | 47k                    |

Sensor type is stored in `Configuration::sensorType` and can be set over CAN with
`WB_MSG_SET_SENS_TYPE`. Only the driver of the selected sensor is an output, the other two
float. The sampling thread moves the driver to the new pin when the type changes.

`build_wideband.sh` writes the images to `deliver/f0_module_v2/`. It does not touch
`for_rusefi/`, which holds the stock f0_module image that rusEFI flashes over CAN: do not use
the ECU's wideband update on this board.
