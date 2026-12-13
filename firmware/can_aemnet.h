#pragma once

#include <cstdint>

#include "port.h"

// AEMnet UEGO frame, so ECUs and dashes that read that format can use the module
void SendAemNetUEGOFormat(Configuration* cfg, uint8_t ch);
