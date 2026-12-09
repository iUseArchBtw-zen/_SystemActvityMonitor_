#pragma once
#include <cstdint>
#include "platform/ICpuCollector.h"

class WinCpuCollector : public ICpuCollector{
    public:
        double getCpu() override;

    private:
        bool readTimes(uint64_t &idle, uint64_t &total);

        bool hasPrevious = false;
        uint64_t prevIdle = 0;
        uint64_t prevTotal = 0;
};
