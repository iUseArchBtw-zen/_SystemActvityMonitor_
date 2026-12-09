#pragma once
#include <memory>
#include "platform/ICpuCollector.h"
#include "platform/IRamCollector.h"

class IMonitorFactory{
    public:
        virtual ~IMonitorFactory() = default;
        virtual std::unique_ptr<ICpuCollector> createCpuCollector() = 0;
        virtual std::unique_ptr<IRamCollector> createRamCollector() = 0;
};
