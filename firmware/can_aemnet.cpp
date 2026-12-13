#include "hal.h"

#include "can.h"
#include "can_helper.h"
#include "can_aemnet.h"
#include "heater_control.h"
#include "lambda_conversion.h"
#include "sampling.h"
#include "port.h"
#include "wideband_config.h"

// 29 bit ID 0x180 + offset, 500 kbps, 100 Hz, big endian, DLC 8
#define AEMNET_UEGO_BASE_ID 0x00000180

namespace aemnet
{
struct UEGOData
{
    // 0.0001 lambda/bit, 0 to 6.5535 lambda
    uint8_t LambdaHi;
    uint8_t LambdaLo;
    // 0.001 %/bit, -32.768 % to 32.767 %
    uint8_t OxygenHi;
    uint8_t OxygenLo;
    // 0.1 V/bit, 0 to 25.5 V
    uint8_t SystemVolts;
    uint8_t reserved;
    // bit 1: Bosch LSU4.9 detected
    // bit 5: free-air cal in use
    // bit 7: lambda data valid
    uint8_t Flags;
    // bit 6: sensor fault
    uint8_t Faults;
} __attribute__((packed));

static_assert(sizeof(UEGOData) == 8);
} // namespace aemnet

void SendAemNetUEGOFormat(Configuration* cfg, uint8_t ch)
{
#ifndef AEMNET_UEGO_ALWAYS_ON
    if (!cfg->afr[ch].AemNetTx) {
        return;
    }
#endif

    const auto& sampler = GetSampler(ch);
    const auto& heater = GetHeaterController(ch);

    float lambda = GetLambda(ch);
    float nernstDc = sampler.GetNernstDc();
    bool valid = heater.IsRunningClosedLoop() &&
                 nernstDc > (NERNST_TARGET - 0.1f) && nernstDc < (NERNST_TARGET + 0.1f) &&
                 lambda > 0.6f;

    float lambdaRaw = lambda * 10000;
    uint16_t lambdaBits = lambdaRaw < 0 ? 0 : (lambdaRaw > 65535 ? 65535 : (uint16_t)lambdaRaw);

#if defined(HEATER_INPUT_DIVIDER)
    float volts = sampler.GetInternalHeaterVoltage();
#ifdef HEATER_SENSE_ABSENT_VOLTS
    if (volts < HEATER_SENSE_ABSENT_VOLTS) {
        volts = GetRemoteBatteryVoltage();
    }
#endif
#elif defined(BOARD_HAS_VOLTAGE_SENSE)
    float volts = GetSupplyVoltage();
#else
    // No local supply sense on this board
    float volts = 0;
#endif

#ifdef AEMNET_UEGO_ALWAYS_ON
    // Same index as the rusEFI frames (SEL pins or the ECU's set index), so two modules
    // on one bus do not both send on 0x180
    uint8_t idOffset = cfg->afr[ch].RusEfiIdx;
#else
    uint8_t idOffset = cfg->afr[ch].AemNetIdOffset;
#endif

    CanTxTyped<aemnet::UEGOData> frame(AEMNET_UEGO_BASE_ID + idOffset, true);

    frame.get().LambdaHi = lambdaBits >> 8;
    frame.get().LambdaLo = lambdaBits & 0xff;
    frame.get().SystemVolts = volts * 10;
    frame.get().Flags =
        ((GetSensorType() == SensorType::LSU49) ? 0x02 : 0x00) |
        (valid ? 0x80 : 0x00);
    frame.get().Faults = (heater.GetHeaterState() == HeaterState::Stopped) ? 0x40 : 0x00;
}
