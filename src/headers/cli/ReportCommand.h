#pragma once
#include "cli/ICommand.h"
#include "reporting/IReportingService.h"

class ReportCommand : public ICommand{
    public:
        ReportCommand(IReportingService &service) : service(service){}
        int execute(const std::vector<std::string> &args) override;
        std::string description() override;

    private:
        bool isPeriod(const std::string &name);
        int64_t periodStart(const std::string &name, int64_t now);
        void printUsage();

        IReportingService &service;
};
