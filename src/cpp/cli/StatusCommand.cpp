#include "cli/StatusCommand.h"
#include <iostream>
#include "Config.h"
#include "utils/TextUtils.h"

int StatusCommand::execute(const std::vector<std::string> &args){
    std::unique_ptr<ICpuCollector> cpu = monitorFactory.createCpuCollector();
    std::unique_ptr<IRamCollector> ram = monitorFactory.createRamCollector();
    std::unique_ptr<ISwitchingWindowEventHandler> window = eventFactory.createSwitchingWindowEventHandler();
    std::unique_ptr<IIdleDetector> idle = eventFactory.createIdleDetector();

    double gb = 1024.0 * 1024.0 * 1024.0;
    uint32_t idleSeconds = idle->getIdleSeconds();

    std::cout << "CPU:           " << textutils::formatPercent(cpu->getCpu()) << std::endl;
    std::cout << "RAM:           " << textutils::formatPercent(ram->getRamPercentage())
              << " (вільно " << textutils::formatNumber(ram->getRamAvailPhys() / gb, 1)
              << " з " << textutils::formatNumber(ram->getRamTotalPhys() / gb, 1) << " ГБ)" << std::endl;
    std::cout << "Активне вікно: " << window->getActiveProcessName() << std::endl;
    std::cout << "Без введення:  " << textutils::formatDuration(idleSeconds);
    if (idleSeconds >= config::kIdleThresholdSec){
        std::cout << " (простій)";
    }
    std::cout << std::endl;
    return 0;
}

std::string StatusCommand::description(){
    return "status                   - поточні CPU, RAM, активне вікно";
}
