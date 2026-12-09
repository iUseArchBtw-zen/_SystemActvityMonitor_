#include "platform/windows/WinEventFactory.h"
#include "platform/windows/WinKeyboardEventHandler.h"
#include "platform/windows/WinMouseEventHandler.h"
#include "platform/windows/WinSwitchingWindowEventHandler.h"
#include "platform/windows/WinIdleDetector.h"
#include "platform/windows/WinEventLoop.h"

std::unique_ptr<IKeyboardEventHandler> WinEventFactory::createKeyboardEventHandler(){
    return std::make_unique<WinKeyboardEventHandler>();
}

std::unique_ptr<IMouseEventHandler> WinEventFactory::createMouseEventHandler(){
    return std::make_unique<WinMouseEventHandler>();
}

std::unique_ptr<ISwitchingWindowEventHandler> WinEventFactory::createSwitchingWindowEventHandler(){
    return std::make_unique<WinSwitchingWindowEventHandler>();
}

std::unique_ptr<IIdleDetector> WinEventFactory::createIdleDetector(){
    return std::make_unique<WinIdleDetector>();
}

std::unique_ptr<IEventLoop> WinEventFactory::createEventLoop(){
    return std::make_unique<WinEventLoop>();
}
