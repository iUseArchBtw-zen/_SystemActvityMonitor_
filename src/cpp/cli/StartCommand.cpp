#include "cli/StartCommand.h"
#include <iostream>
#include "Config.h"
#include "utils/TextUtils.h"

int StartCommand::execute(const std::vector<std::string> &args){
    uint32_t interval = config::kSampleIntervalSec;

    if (!args.empty()){
        if (!textutils::isNumber(args[0])){
            std::cout << "Інтервал має бути числом від 1 до 3600 секунд" << std::endl;
            return 1;
        }
        int value = std::stoi(args[0]);
        if (value < 1 || value > 3600){
            std::cout << "Інтервал має бути числом від 1 до 3600 секунд" << std::endl;
            return 1;
        }
        interval = value;
    }

    return service.run(interval);
}

std::string StartCommand::description(){
    return "start [секунди]          - запустити збір статистики (Ctrl+C - зупинити)";
}
