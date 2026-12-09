#pragma once
#include <cstdint>

class IRamCollector{
    public:
        virtual ~IRamCollector() = default;
        virtual double getRamPercentage() = 0;
        virtual uint64_t getRamTotalPhys() = 0;
        virtual uint64_t getRamAvailPhys() = 0;
};
