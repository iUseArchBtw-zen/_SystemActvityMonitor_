#pragma once
#include <string>
#include <vector>

class ICommand{
    public:
        virtual ~ICommand() = default;
        virtual int execute(const std::vector<std::string> &args) = 0;
        virtual std::string description() = 0;
};
