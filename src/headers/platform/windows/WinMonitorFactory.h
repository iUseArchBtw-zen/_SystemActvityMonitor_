#pragma once
#include "platform/IMonitorFactory.h"

class WinMonitorFactory : public IMonitorFactory{
    public:
        std::unique_ptr<ICpuCollector> createCpuCollector() override;
        std::unique_ptr<IRamCollector> createRamCollector() override;
};
