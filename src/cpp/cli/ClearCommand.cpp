#include "cli/ClearCommand.h"
#include <iostream>
#include "utils/TextUtils.h"
#include "utils/TimeUtils.h"

int ClearCommand::execute(const std::vector<std::string> &args){
    if (args.size() != 1 || !textutils::isNumber(args[0])){
        std::cout << "Використання: clear <днів> - видалити знімки, старіші за вказану кількість днів" << std::endl;
        return 1;
    }

    int days = std::stoi(args[0]);
    if (days < 1){
        std::cout << "Кількість днів має бути не менше 1" << std::endl;
        return 1;
    }

    int64_t border = timeutils::nowSeconds() - static_cast<int64_t>(days) * 60 * 60 * 24;
    int removed = repository.removeOlderThan(border);
    if (removed < 0){
        return 1;
    }

    std::cout << "Видалено знімків: " << removed << " (старіші за " << days << " дн.)" << std::endl;
    return 0;
}

std::string ClearCommand::description(){
    return "clear <днів>             - видалити дані, старіші за N днів";
}
