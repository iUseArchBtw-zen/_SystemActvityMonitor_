#include <iostream>
#include <memory>
#include <string>
#include <windows.h>

#include "Config.h"
#include "platform/windows/WinMonitorFactory.h"
#include "platform/windows/WinEventFactory.h"
#include "storage/SqliteRepository.h"
#include "monitoring/MonitoringService.h"
#include "reporting/ReportingService.h"
#include "cli/Invoker.h"
#include "cli/StartCommand.h"
#include "cli/StatusCommand.h"
#include "cli/ReportCommand.h"
#include "cli/HelpCommand.h"
#include "cli/ClearCommand.h"

namespace{
    std::string getExeFolder(){
        wchar_t buffer[MAX_PATH];
        DWORD length = GetModuleFileNameW(nullptr, buffer, MAX_PATH);
        if (length == 0){
            return "";
        }

        std::wstring path(buffer, length);
        size_t slash = path.find_last_of(L"\\/");
        if (slash == std::wstring::npos){
            return "";
        }
        std::wstring folder = path.substr(0, slash + 1);

        int size = WideCharToMultiByte(CP_UTF8, 0, folder.c_str(), folder.size(), nullptr, 0, nullptr, nullptr);
        std::string result(size, '\0');
        WideCharToMultiByte(CP_UTF8, 0, folder.c_str(), folder.size(), &result[0], size, nullptr, nullptr);
        return result;
    }
}

int main(int argc, char *argv[]){
    SetConsoleOutputCP(CP_UTF8);

    std::string dbPath = getExeFolder() + config::kDbFileName;

    std::unique_ptr<IMonitorFactory> monitorFactory = std::make_unique<WinMonitorFactory>();
    std::unique_ptr<IEventFactory> eventFactory = std::make_unique<WinEventFactory>();

    SqliteRepository repository(dbPath);
    if (!repository.isOpen()){
        return 1;
    }

    MonitoringService monitoring(*monitorFactory, *eventFactory, repository, config::kIdleThresholdSec);
    ReportingService reporting(repository);

    Invoker invoker;
    invoker.registerCommand("start", std::make_unique<StartCommand>(monitoring));
    invoker.registerCommand("status", std::make_unique<StatusCommand>(*monitorFactory, *eventFactory));
    invoker.registerCommand("report", std::make_unique<ReportCommand>(reporting));
    invoker.registerCommand("clear", std::make_unique<ClearCommand>(repository));
    invoker.registerCommand("help", std::make_unique<HelpCommand>(invoker));

    return invoker.run(argc, argv);
}
