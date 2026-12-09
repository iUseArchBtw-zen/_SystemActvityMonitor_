#pragma once
#include <cstdint>
#include "platform/IRamCollector.h"

class WinRamCollector : public IRamCollector{
    public:
        double getRamPercentage() override;
        uint64_t getRamTotalPhys() override;
        uint64_t getRamAvailPhys() override;
};
