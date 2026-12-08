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

## Analog output

PA4 (TIM14_CH1, AF4) drives a 0-5 V analog output: PWM at SYSCLK / 4096 (11.7 kHz), two RC
low-pass stages (3.3k/100n), then an MCP6001 non-inverting op-amp on +5 V with gain
1 + 10k/20k = 1.5 (`AUXOUT_GAIN`), so 0-3.3 V at the pin becomes 0-4.95 V on J1 pin 7.
This circuit is on the rev 2.1 PCB (sheet "Analog Out"). On rev 2.0, PA4 is unconnected.

The curve and source come from `Configuration::auxOutBins`, `auxOutValues` and
`auxOutputSource`. The default is AFR 8.5-18.0 mapped linearly to 0-5 V.

The F042 has no RAM for one more thread, so `AUXOUT_IN_SAMPLING_THREAD` makes the sampling
thread update the output, at most every 10 ms. The configuration pointer is taken once in
`InitAuxDac()`: `GetConfiguration()` builds a whole `Configuration` on the stack, which does
not fit in the sampling thread stack.
