#pragma once
#include "cli/ICommand.h"
#include "monitoring/IMonitoringService.h"

class StartCommand : public ICommand{
    public:
        StartCommand(IMonitoringService &service) : service(service){}
        int execute(const std::vector<std::string> &args) override;
        std::string description() override;

    private:
        IMonitoringService &service;
};
