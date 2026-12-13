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

// *******************************
//    Pump control
// *******************************
// LSU4.9 / LSU ADV pump PID. The default build keeps the common gain (Kp 50, Ki 10000), which
// suits genuine Bosch sensors. The PUMP_GAIN=50 build (build_wideband.sh) halves Kp and Ki for
// OEM LSU4.9 sensors: with one of those the loop oscillates at the common gain (bench: pump duty
// rail to rail in free air and near lambda 1). Halving Kp and Ki matches an ECU pump gain of 50%,
// but keeps the integrator clamp at 10, so the full pump current is still available.
#ifdef PUMP_GAIN_HALF
#define BOSCH_PUMP_KP 25
#define BOSCH_PUMP_KI 5000
#endif

// On Cortex-M0 a BKPT without a debugger attached locks the core up instead of
// being ignored, so the fault handlers would never reach their reset.
#define FAULT_RESET_WITHOUT_BKPT

// *******************************
//    Analog output
// *******************************
// PA4 PWM -> two RC stages (3.3k/100n) -> MCP6001 non-inverting, gain 1 + 10k/20k (rusEFI-Wideband v2.1):
// 0-3.3V becomes 0-4.95V. Keep in sync with R38/R39 on the analog_out sheet.
#define AUXOUT_GAIN ((10.0 + 20.0) / 20.0)

// *******************************
//    Standalone mode (ECUs other than rusEFI)
// *******************************
// Always send the AEMnet UEGO frame next to the rusEFI frames, whatever the stored config
// says, so any ECU that reads that format can use the module. The ID is 0x180 + the module's
// rusEFI index: 0x180 for the first module, 0x181 for the second, and so on.
#define AEMNET_UEGO_ALWAYS_ON
// Send the rusEFI frames (0x190/0x191) only while a rusEFI ECU sends its status frame
#define RUSEFI_FRAMES_ONLY_WITH_ECU

// *******************************
//    Heater supply sense
// *******************************
// The heater supply reaches PB0 through a 100k/10k divider, so the module
// heats on its own measured voltage, with or without a rusEFI ECU.
#define HEATER_INPUT_DIVIDER (10.0 / (10.0 + 100.0))
#define HEATER_FILTER_ALPHA (0.1f)
// Under 1 V the divider is taken as not connected (the WBO on the Mazduino-6CH-WBO ECU leaves
// its top open), and the battery voltage from the ECU status frame is used instead.
#define HEATER_SENSE_ABSENT_VOLTS (1.0f)
