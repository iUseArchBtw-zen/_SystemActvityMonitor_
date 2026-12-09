#include "reporting/ReportingService.h"
#include <algorithm>
#include <iostream>
#include <map>
#include "utils/TextUtils.h"
#include "utils/TimeUtils.h"

namespace{
    struct DayStats{
        int64_t activeSeconds = 0;
        int64_t idleSeconds = 0;
    };

    void printTitle(const std::string &title){
        std::cout << std::endl << title << std::endl;
        std::cout << std::string(textutils::utf8Length(title), '=') << std::endl;
    }

    void printRow(const std::string &label, const std::string &value){
        std::cout << "  " << textutils::padRight(label, 34) << value << std::endl;
    }

    std::string durationWithPercent(int64_t part, int64_t total){
        double percent = 0.0;
        if (total > 0){
            percent = 100.0 * part / total;
        }
        return textutils::formatDuration(part) + " (" + textutils::formatPercent(percent) + ")";
    }

    int64_t durationOf(const std::vector<Snapshot> &rows, size_t index){
        int64_t interval = rows[index].intervalSec;
        if (interval <= 0){
            interval = 1;
        }
        if (index + 1 < rows.size()){
            int64_t gap = rows[index + 1].timeStamp - rows[index].timeStamp;
            if (gap > 0 && gap <= 2 * interval){
                return gap;
            }
        }
        return interval;
    }

    bool isBrowser(const std::string &process){
        std::string name = textutils::toLower(process);
        return name == "chrome.exe" || name == "msedge.exe" || name == "firefox.exe" ||
               name == "opera.exe" || name == "brave.exe" || name == "vivaldi.exe" ||
               name == "browser.exe" || name == "iexplore.exe" || name == "chromium.exe";
    }

    bool longerFirst(const std::pair<std::string, int64_t> &a, const std::pair<std::string, int64_t> &b){
        return a.second > b.second;
    }
}

ReportingService::ReportingService(ISnapshotRepository &repository) : repository(repository){}

std::vector<std::string> ReportingService::reportTypes(){
    std::vector<std::string> types;
    types.push_back("summary");
    types.push_back("browser");
    types.push_back("cpu");
    types.push_back("work");
    return types;
}

bool ReportingService::buildReport(const std::string &type, int64_t from, int64_t to){
    bool known = type == "all";
    std::vector<std::string> types = reportTypes();
    for (const std::string &name : types){
        if (name == type){
            known = true;
        }
    }
    if (!known){
        return false;
    }

    std::vector<Snapshot> rows = repository.findByPeriod(from, to);
    if (rows.empty()){
        std::cout << "Немає даних за обраний період" << std::endl;
        return true;
    }

    if (type == "all" || type == "summary"){
        printSummary(rows);
    }
    if (type == "all" || type == "browser"){
        printBrowserTime(rows);
    }
    if (type == "all" || type == "cpu"){
        printCpuByHour(rows);
    }
    if (type == "all" || type == "work"){
        printWorkTime(rows);
    }
    return true;
}

void ReportingService::printSummary(const std::vector<Snapshot> &rows){
    int64_t activeSeconds = 0;
    int64_t idleSeconds = 0;
    uint64_t keyPresses = 0;
    uint64_t mouseClicks = 0;
    double mouseDistance = 0.0;
    uint64_t windowSwitches = 0;
    uint64_t windowsOpened = 0;
    double cpuSum = 0.0;
    double ramSum = 0.0;
    std::map<std::string, int64_t> applicationTime;

    for (size_t i = 0; i < rows.size(); i++){
        const Snapshot &snapshot = rows[i];
        int64_t duration = durationOf(rows, i);

        if (snapshot.idle){
            idleSeconds += duration;
        }
        else{
            activeSeconds += duration;
            applicationTime[snapshot.activeProcess] += duration;
        }

        keyPresses += snapshot.keyPresses;
        mouseClicks += snapshot.mouseClicks;
        mouseDistance += snapshot.mouseDistance;
        windowSwitches += snapshot.windowSwitches;
        windowsOpened += snapshot.windowsOpened;
        cpuSum += snapshot.cpu;
        ramSum += snapshot.ram;
    }

    int64_t total = activeSeconds + idleSeconds;

    printTitle("Загальна статистика");
    printRow("Період", timeutils::formatDateTime(rows.front().timeStamp) + " - " +
                       timeutils::formatDateTime(rows.back().timeStamp));
    printRow("Знімків", std::to_string(rows.size()));
    printRow("Комп'ютер працював", textutils::formatDuration(total));
    printRow("Активна робота", durationWithPercent(activeSeconds, total));
    printRow("Простій", durationWithPercent(idleSeconds, total));
    printRow("Середнє навантаження CPU", textutils::formatPercent(cpuSum / rows.size()));
    printRow("Середнє використання RAM", textutils::formatPercent(ramSum / rows.size()));
    printRow("Натискань клавіш", std::to_string(keyPresses));
    printRow("Кліків миші", std::to_string(mouseClicks));
    printRow("Переміщення миші", textutils::formatNumber(mouseDistance, 0) + " px");
    printRow("Перемикань вікон", std::to_string(windowSwitches));
    printRow("Відкрито вікон", std::to_string(windowsOpened));

    std::vector<std::pair<std::string, int64_t>> top;
    for (const std::pair<const std::string, int64_t> &app : applicationTime){
        top.push_back(app);
    }
    std::sort(top.begin(), top.end(), longerFirst);
    if (top.size() > 5){
        top.resize(5);
    }

    if (!top.empty()){
        std::cout << "Топ програм за активним часом:" << std::endl;
        for (const std::pair<std::string, int64_t> &app : top){
            printRow("  " + app.first, durationWithPercent(app.second, activeSeconds));
        }
    }
}

void ReportingService::printBrowserTime(const std::vector<Snapshot> &rows){
    int64_t activeSeconds = 0;
    int64_t browserSeconds = 0;
    std::map<std::string, int64_t> perBrowser;

    for (size_t i = 0; i < rows.size(); i++){
        if (rows[i].idle){
            continue;
        }

        int64_t duration = durationOf(rows, i);
        activeSeconds += duration;
        if (isBrowser(rows[i].activeProcess)){
            browserSeconds += duration;
            perBrowser[rows[i].activeProcess] += duration;
        }
    }

    double percent = 0.0;
    if (activeSeconds > 0){
        percent = 100.0 * browserSeconds / activeSeconds;
    }

    printTitle("Час у веб-браузері");
    printRow("Активний час (без простою)", textutils::formatDuration(activeSeconds));
    printRow("З них у браузері", textutils::formatDuration(browserSeconds));
    printRow("Частка часу в браузері", textutils::formatPercent(percent));

    if (!perBrowser.empty()){
        std::cout << "За браузерами:" << std::endl;
        for (const std::pair<const std::string, int64_t> &browser : perBrowser){
            printRow("  " + browser.first, durationWithPercent(browser.second, activeSeconds));
        }
    }
}

void ReportingService::printCpuByHour(const std::vector<Snapshot> &rows){
    double cpuSum[24];
    int count[24];
    for (int hour = 0; hour < 24; hour++){
        cpuSum[hour] = 0.0;
        count[hour] = 0;
    }

    for (size_t i = 0; i < rows.size(); i++){
        int hour = timeutils::hourOf(rows[i].timeStamp);
        cpuSum[hour] += rows[i].cpu;
        count[hour]++;
    }

    printTitle("Середнє навантаження CPU по годинах");
    for (int hour = 0; hour < 24; hour++){
        if (count[hour] > 0){
            std::string label = textutils::twoDigits(hour) + ":00 - " + textutils::twoDigits(hour) + ":59";
            printRow(label, textutils::formatPercent(cpuSum[hour] / count[hour]));
        }
    }
}

void ReportingService::printWorkTime(const std::vector<Snapshot> &rows){
    std::map<std::string, DayStats> days;

    for (size_t i = 0; i < rows.size(); i++){
        std::string day = timeutils::dayKey(rows[i].timeStamp);
        int64_t duration = durationOf(rows, i);
        if (rows[i].idle){
            days[day].idleSeconds += duration;
        }
        else{
            days[day].activeSeconds += duration;
        }
    }

    printTitle("Час роботи комп'ютера по днях");

    int64_t totalActive = 0;
    int64_t totalRunning = 0;
    for (const std::pair<const std::string, DayStats> &day : days){
        int64_t running = day.second.activeSeconds + day.second.idleSeconds;
        totalActive += day.second.activeSeconds;
        totalRunning += running;
        printRow(day.first, "увімкнено " + textutils::formatDuration(running) +
                            ", активно " + textutils::formatDuration(day.second.activeSeconds) +
                            ", простій " + textutils::formatDuration(day.second.idleSeconds));
    }

    int64_t dayCount = days.size();
    printRow("Днів у вибірці", std::to_string(dayCount));
    printRow("Середній час роботи за день", textutils::formatDuration(totalRunning / dayCount));
    printRow("Середній активний час за день", textutils::formatDuration(totalActive / dayCount));
}
