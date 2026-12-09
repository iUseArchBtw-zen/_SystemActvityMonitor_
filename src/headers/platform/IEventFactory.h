#pragma once
#include <memory>
#include "platform/IKeyboardEventHandler.h"
#include "platform/IMouseEventHandler.h"
#include "platform/ISwitchingWindowEventHandler.h"
#include "platform/IIdleDetector.h"
#include "platform/IEventLoop.h"

class IEventFactory{
    public:
        virtual ~IEventFactory() = default;
        virtual std::unique_ptr<IKeyboardEventHandler> createKeyboardEventHandler() = 0;
        virtual std::unique_ptr<IMouseEventHandler> createMouseEventHandler() = 0;
        virtual std::unique_ptr<ISwitchingWindowEventHandler> createSwitchingWindowEventHandler() = 0;
        virtual std::unique_ptr<IIdleDetector> createIdleDetector() = 0;
        virtual std::unique_ptr<IEventLoop> createEventLoop() = 0;
};
