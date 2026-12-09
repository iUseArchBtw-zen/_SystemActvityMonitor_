#include "platform/windows/WinMonitorFactory.h"
#include "platform/windows/WinCpuCollector.h"
#include "platform/windows/WinRamCollector.h"

std::unique_ptr<ICpuCollector> WinMonitorFactory::createCpuCollector(){
    return std::make_unique<WinCpuCollector>();
}

std::unique_ptr<IRamCollector> WinMonitorFactory::createRamCollector(){
    return std::make_unique<WinRamCollector>();
}
