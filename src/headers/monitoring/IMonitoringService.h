#pragma once
#include <cstdint>

class IMonitoringService{
    public:
        virtual ~IMonitoringService() = default;
        virtual int run(uint32_t intervalSec) = 0;
};
