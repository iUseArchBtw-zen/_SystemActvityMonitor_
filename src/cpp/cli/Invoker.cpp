#include "cli/Invoker.h"
#include <iostream>
#include <vector>

void Invoker::registerCommand(const std::string &name, std::unique_ptr<ICommand> command){
    commands[name] = std::move(command);
}

int Invoker::run(int argc, char *argv[]){
    if (argc < 2){
        printHelp();
        return 1;
    }

    std::string name = argv[1];
    std::vector<std::string> args(argv + 2, argv + argc);

    std::map<std::string, std::unique_ptr<ICommand>>::iterator it = commands.find(name);
    if (it == commands.end()){
        std::cout << "Unknown command: " << name << std::endl;
        printHelp();
        return 1;
    }
    return it->second->execute(args);
}

void Invoker::printHelp(){
    std::cout << "Використання: SystemActivityMonitor <команда> [аргументи]" << std::endl << std::endl;
    std::cout << "Команди:" << std::endl;
    std::map<std::string, std::unique_ptr<ICommand>>::iterator it;
    for (it = commands.begin(); it != commands.end(); it++){
        std::cout << "  " << it->second->description() << std::endl;
    }
}
