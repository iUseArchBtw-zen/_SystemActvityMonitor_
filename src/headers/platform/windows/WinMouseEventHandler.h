#pragma once
#include "platform/IMouseEventHandler.h"

class WinMouseEventHandler : public IMouseEventHandler{
    public:
        ~WinMouseEventHandler() override;
        bool start() override;
        void stop() override;
        MouseStats takeStats() override;
};
