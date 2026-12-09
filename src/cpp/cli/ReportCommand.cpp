#include "cli/ReportCommand.h"
#include <iostream>
#include <fstream>
#include "utils/TimeUtils.h"

bool ReportCommand::isPeriod(const std::string &name){
    return name == "hour" || name == "day" || name == "today" ||
           name == "week" || name == "month" || name == "all";
}

int64_t ReportCommand::periodStart(const std::string &name, int64_t now){
    if (name == "hour"){
        return now - 60 * 60;
    }
    if (name == "day"){
        return now - 60 * 60 * 24;
    }
    if (name == "week"){
        return now - 60 * 60 * 24 * 7;
    }
    if (name == "month"){
        return now - 60 * 60 * 24 * 30;
    }
    if (name == "today"){
        return timeutils::startOfToday();
    }
    return 0;
}

void ReportCommand::printUsage(){
    std::cout << "Використання: report [тип] [період] [--out файл]" << std::endl;
    std::cout << "  тип:    all";
    std::vector<std::string> types = service.reportTypes();
    for (const std::string &type : types){
        std::cout << ", " << type;
    }
    std::cout << std::endl;
    std::cout << "  період: hour, day, today, week, month, all" << std::endl;
    std::cout << "  --out файл - зберегти звіт у файл" << std::endl;
}

int ReportCommand::execute(const std::vector<std::string> &args){
    std::string type = "all";
    std::string period = "day";
    std::string outFile = "";
    std::vector<std::string> words;

    for (size_t i = 0; i < args.size(); i++){
        if (args[i] == "--out"){
            if (i + 1 >= args.size()){
                printUsage();
                return 1;
            }
            outFile = args[i + 1];
            i++;
        }
        else{
            words.push_back(args[i]);
        }
    }

    if (words.size() > 2){
        printUsage();
        return 1;
    }
    if (words.size() >= 1){
        if (isPeriod(words[0])){
            period = words[0];
        }
        else{
            type = words[0];
            if (words.size() == 2){
                period = words[1];
            }
        }
    }
    if (!isPeriod(period)){
        printUsage();
        return 1;
    }

    int64_t now = timeutils::nowSeconds();

    if (outFile.empty()){
        if (!service.buildReport(type, periodStart(period, now), now)){
            printUsage();
            return 1;
        }
        return 0;
    }

    std::ofstream file(outFile);
    if (!file.is_open()){
        std::cout << "Не вдалося створити файл " << outFile << std::endl;
        return 1;
    }

    std::streambuf *console = std::cout.rdbuf(file.rdbuf());
    bool built = service.buildReport(type, periodStart(period, now), now);
    std::cout.rdbuf(console);

    if (!built){
        printUsage();
        return 1;
    }
    std::cout << "Звіт збережено у файл " << outFile << std::endl;
    return 0;
}

std::string ReportCommand::description(){
    return "report [тип] [період]    - звіти: summary, browser, cpu, work, --out файл";
}
