#pragma once
#include "platform/IEventFactory.h"

class WinEventFactory : public IEventFactory{
    public:
        std::unique_ptr<IKeyboardEventHandler> createKeyboardEventHandler() override;
        std::unique_ptr<IMouseEventHandler> createMouseEventHandler() override;
        std::unique_ptr<ISwitchingWindowEventHandler> createSwitchingWindowEventHandler() override;
        std::unique_ptr<IIdleDetector> createIdleDetector() override;
        std::unique_ptr<IEventLoop> createEventLoop() override;
};
