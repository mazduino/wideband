#pragma once

// Fundamental board constants
#define VCC_VOLTS (3.3f)
#define HALF_VCC (VCC_VOLTS / 2)
#define ADC_MAX_COUNT (4095)
#define ADC_OVERSAMPLE 24

// *******************************
//    Nernst voltage & ESR sense
// *******************************
#define NERNST_INPUT_GAIN (2.7f)

#define AFR_CHANNELS 1

// *******************************
//    Nernst voltage & ESR sense
// *******************************
#define VM_RESISTOR_VALUE (10)

// On Cortex-M0 a BKPT without a debugger attached locks the core up instead of
// being ignored, so the fault handlers would never reach their reset.
#define FAULT_RESET_WITHOUT_BKPT

// *******************************
//    Analog output
// *******************************
// PA4 PWM -> two RC stages (3.3k/100n) -> MCP6001 non-inverting, gain 1 + 10k/20k (rusEFI-Wideband v2.1):
// 0-3.3V becomes 0-4.95V. Keep in sync with R38/R39 on the analog_out sheet.
#define AUXOUT_GAIN ((10.0 + 20.0) / 20.0)

