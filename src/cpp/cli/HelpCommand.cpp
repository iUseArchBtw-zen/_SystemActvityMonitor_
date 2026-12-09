#include "cli/HelpCommand.h"
#include <iostream>

int HelpCommand::execute(const std::vector<std::string> &args){
    invoker.printHelp();
    std::cout << std::endl << "Приклади:" << std::endl;
    std::cout << "  SystemActivityMonitor start" << std::endl;
    std::cout << "  SystemActivityMonitor report today" << std::endl;
    std::cout << "  SystemActivityMonitor report browser week" << std::endl;
    std::cout << "  SystemActivityMonitor report cpu month" << std::endl;
    std::cout << "  SystemActivityMonitor report week --out report.txt" << std::endl;
    std::cout << "  SystemActivityMonitor clear 90" << std::endl;
    return 0;
}

std::string HelpCommand::description(){
    return "help                     - ця довідка";
}
