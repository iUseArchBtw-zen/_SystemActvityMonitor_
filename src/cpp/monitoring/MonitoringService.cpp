#include "monitoring/MonitoringService.h"
#include <iostream>
#include "monitoring/SnapshotCollector.h"
#include "monitoring/SnapshotSaver.h"

MonitoringService::MonitoringService(IMonitorFactory &monitorFactory, IEventFactory &eventFactory,
                                     ISnapshotRepository &repository, uint32_t idleThresholdSec)
    : monitorFactory(monitorFactory), eventFactory(eventFactory),
      repository(repository), idleThresholdSec(idleThresholdSec){}

int MonitoringService::run(uint32_t intervalSec){
    std::unique_ptr<ICpuCollector> cpu = monitorFactory.createCpuCollector();
    std::unique_ptr<IRamCollector> ram = monitorFactory.createRamCollector();
    std::unique_ptr<IKeyboardEventHandler> keyboard = eventFactory.createKeyboardEventHandler();
    std::unique_ptr<IMouseEventHandler> mouse = eventFactory.createMouseEventHandler();
    std::unique_ptr<ISwitchingWindowEventHandler> window = eventFactory.createSwitchingWindowEventHandler();
    std::unique_ptr<IIdleDetector> idle = eventFactory.createIdleDetector();
    std::unique_ptr<IEventLoop> loop = eventFactory.createEventLoop();

    if (!keyboard->start()){
        std::cout << "Failed to install keyboard hook" << std::endl;
        return 1;
    }
    if (!mouse->start()){
        std::cout << "Failed to install mouse hook" << std::endl;
        return 1;
    }
    if (!window->start()){
        std::cout << "Failed to install window hook" << std::endl;
        return 1;
    }

    SnapshotCollector collector(*cpu, *ram, *keyboard, *mouse, *window, *idle, idleThresholdSec);
    SnapshotSaver saver(collector, repository, intervalSec);

    cpu->getCpu();

    std::cout << "Моніторинг запущено. Знімок кожні " << intervalSec << " с, простій після "
              << idleThresholdSec << " с без введення." << std::endl;
    std::cout << "Ctrl+C — зупинити." << std::endl;

    loop->run(intervalSec * 1000, saver);

    keyboard->stop();
    mouse->stop();
    window->stop();
    std::cout << std::endl << "Моніторинг зупинено. Збережено знімків: " << saver.getSavedCount() << std::endl;
    return 0;
}
