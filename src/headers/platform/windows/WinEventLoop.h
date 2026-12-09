#pragma once
#include "platform/IEventLoop.h"

class WinEventLoop : public IEventLoop{
    public:
        void run(uint32_t intervalMs, ITickListener &listener) override;
};
