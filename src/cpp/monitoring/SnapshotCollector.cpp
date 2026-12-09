#include "monitoring/SnapshotCollector.h"
#include "utils/TimeUtils.h"

SnapshotCollector::SnapshotCollector(ICpuCollector &cpu, IRamCollector &ram,
                                     IKeyboardEventHandler &keyboard, IMouseEventHandler &mouse,
                                     ISwitchingWindowEventHandler &window, IIdleDetector &idle,
                                     uint32_t idleThresholdSec)
    : cpu(cpu), ram(ram), keyboard(keyboard), mouse(mouse),
      window(window), idle(idle), idleThresholdSec(idleThresholdSec){}

Snapshot SnapshotCollector::collect(uint32_t intervalSec){
    Snapshot snapshot;
    snapshot.timeStamp = timeutils::nowSeconds();
    snapshot.intervalSec = intervalSec;

    snapshot.cpu = cpu.getCpu();
    snapshot.ram = ram.getRamPercentage();

    snapshot.keyPresses = keyboard.takeKeyPressCount();

    MouseStats mouseStats = mouse.takeStats();
    snapshot.mouseClicks = mouseStats.clicks;
    snapshot.mouseDistance = mouseStats.distance;

    snapshot.windowSwitches = window.takeSwitchCount();
    snapshot.windowsOpened = window.takeOpenedCount();
    snapshot.activeProcess = window.getActiveProcessName();

    snapshot.idleSeconds = idle.getIdleSeconds();
    snapshot.idle = snapshot.idleSeconds >= idleThresholdSec;
    return snapshot;
}
