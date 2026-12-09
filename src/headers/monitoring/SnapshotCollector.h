#pragma once
#include <cstdint>
#include "storage/Snapshot.h"
#include "platform/ICpuCollector.h"
#include "platform/IRamCollector.h"
#include "platform/IKeyboardEventHandler.h"
#include "platform/IMouseEventHandler.h"
#include "platform/ISwitchingWindowEventHandler.h"
#include "platform/IIdleDetector.h"

class SnapshotCollector{
    public:
        SnapshotCollector(ICpuCollector &cpu, IRamCollector &ram,
                          IKeyboardEventHandler &keyboard, IMouseEventHandler &mouse,
                          ISwitchingWindowEventHandler &window, IIdleDetector &idle,
                          uint32_t idleThresholdSec);
        Snapshot collect(uint32_t intervalSec);

    private:
        ICpuCollector &cpu;
        IRamCollector &ram;
        IKeyboardEventHandler &keyboard;
        IMouseEventHandler &mouse;
        ISwitchingWindowEventHandler &window;
        IIdleDetector &idle;
        uint32_t idleThresholdSec;
};
