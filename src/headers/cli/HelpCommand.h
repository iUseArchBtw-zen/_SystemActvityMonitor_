#pragma once
#include "cli/ICommand.h"
#include "cli/Invoker.h"

class HelpCommand : public ICommand{
    public:
        HelpCommand(Invoker &invoker) : invoker(invoker){}
        int execute(const std::vector<std::string> &args) override;
        std::string description() override;

    private:
        Invoker &invoker;
};
