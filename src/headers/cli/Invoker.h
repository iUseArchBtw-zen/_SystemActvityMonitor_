#pragma once
#include <map>
#include <memory>
#include <string>
#include "cli/ICommand.h"

class Invoker{
    public:
        void registerCommand(const std::string &name, std::unique_ptr<ICommand> command);
        int run(int argc, char *argv[]);
        void printHelp();

    private:
        std::map<std::string, std::unique_ptr<ICommand>> commands;
};
