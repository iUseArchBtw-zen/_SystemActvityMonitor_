#pragma once
#include "cli/ICommand.h"
#include "platform/IMonitorFactory.h"
#include "platform/IEventFactory.h"

class StatusCommand : public ICommand{
    public:
        StatusCommand(IMonitorFactory &monitorFactory, IEventFactory &eventFactory)
            : monitorFactory(monitorFactory), eventFactory(eventFactory){}
        int execute(const std::vector<std::string> &args) override;
        std::string description() override;

    private:
        IMonitorFactory &monitorFactory;
        IEventFactory &eventFactory;
};
