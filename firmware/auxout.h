#pragma once

#include <cstdint>

void InitAuxDac();
void AuxOutUpdate();
void SetAuxDac(int channel, float voltage);
