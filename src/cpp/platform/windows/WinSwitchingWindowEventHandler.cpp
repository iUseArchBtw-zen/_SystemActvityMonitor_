#include "platform/windows/WinSwitchingWindowEventHandler.h"
#include <windows.h>
#include <set>

namespace{
    HWINEVENTHOOK foregroundHook = nullptr;
    HWINEVENTHOOK lifecycleHook = nullptr;
    HWND activeWindow = nullptr;
    uint32_t switchCount = 0;
    uint32_t openedCount = 0;
    std::set<HWND> knownWindows;

    bool isApplicationWindow(HWND hwnd){
        if (GetAncestor(hwnd, GA_ROOT) != hwnd){
            return false;
        }
        if (!IsWindowVisible(hwnd)){
            return false;
        }
        LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
        LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
        if ((style & WS_CAPTION) != WS_CAPTION){
            return false;
        }
        if (exStyle & WS_EX_TOOLWINDOW){
            return false;
        }
        return true;
    }

    void CALLBACK HandleWinEvent(HWINEVENTHOOK hWinEventHook, DWORD event, HWND hwnd,
                                 LONG idObject, LONG idChild, DWORD idEventThread, DWORD dwmsEventTime){
        if (hwnd == nullptr){
            return;
        }

        if (event == EVENT_SYSTEM_FOREGROUND){
            if (hwnd != activeWindow){
                activeWindow = hwnd;
                switchCount++;
            }
            return;
        }

        if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF){
            return;
        }

        if (event == EVENT_OBJECT_SHOW){
            if (isApplicationWindow(hwnd) && knownWindows.count(hwnd) == 0){
                knownWindows.insert(hwnd);
                openedCount++;
            }
        }

        if (event == EVENT_OBJECT_DESTROY){
            knownWindows.erase(hwnd);
            if (hwnd == activeWindow){
                activeWindow = nullptr;
            }
        }
    }

    std::wstring fileName(const std::wstring &path){
        size_t slash = path.find_last_of(L"\\/");
        if (slash == std::wstring::npos){
            return path;
        }
        return path.substr(slash + 1);
    }

    std::wstring processPath(DWORD pid){
        HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
        if (process == nullptr){
            return L"";
        }

        wchar_t buffer[MAX_PATH];
        DWORD size = MAX_PATH;
        std::wstring path;
        if (QueryFullProcessImageNameW(process, 0, buffer, &size)){
            path.assign(buffer, size);
        }
        CloseHandle(process);
        return path;
    }

    std::string toUtf8(const std::wstring &text){
        if (text.empty()){
            return "";
        }
        int size = WideCharToMultiByte(CP_UTF8, 0, text.c_str(), text.size(), nullptr, 0, nullptr, nullptr);
        std::string result(size, '\0');
        WideCharToMultiByte(CP_UTF8, 0, text.c_str(), text.size(), &result[0], size, nullptr, nullptr);
        return result;
    }

    struct ChildSearch{
        DWORD hostPid = 0;
        DWORD foundPid = 0;
    };

    BOOL CALLBACK FindChildFromOtherProcess(HWND child, LPARAM lParam){
        ChildSearch *search = reinterpret_cast<ChildSearch*>(lParam);
        DWORD pid = 0;
        GetWindowThreadProcessId(child, &pid);
        if (pid != 0 && pid != search->hostPid){
            search->foundPid = pid;
            return FALSE;
        }
        return TRUE;
    }
}

WinSwitchingWindowEventHandler::~WinSwitchingWindowEventHandler(){
    stop();
}

bool WinSwitchingWindowEventHandler::start(){
    if (foregroundHook != nullptr){
        return true;
    }

    activeWindow = GetForegroundWindow();
    switchCount = 0;
    openedCount = 0;
    knownWindows.clear();

    DWORD flags = WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS;
    foregroundHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND,
                                     nullptr, HandleWinEvent, 0, 0, flags);
    lifecycleHook = SetWinEventHook(EVENT_OBJECT_DESTROY, EVENT_OBJECT_SHOW,
                                    nullptr, HandleWinEvent, 0, 0, flags);

    if (foregroundHook == nullptr || lifecycleHook == nullptr){
        stop();
        return false;
    }
    return true;
}

void WinSwitchingWindowEventHandler::stop(){
    if (foregroundHook != nullptr){
        UnhookWinEvent(foregroundHook);
        foregroundHook = nullptr;
    }
    if (lifecycleHook != nullptr){
        UnhookWinEvent(lifecycleHook);
        lifecycleHook = nullptr;
    }
}

std::string WinSwitchingWindowEventHandler::getActiveProcessName(){
    HWND hwnd = activeWindow;
    if (hwnd == nullptr){
        hwnd = GetForegroundWindow();
    }
    if (hwnd == nullptr){
        return "unknown";
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == 0){
        return "unknown";
    }

    std::wstring name = fileName(processPath(pid));

    if (lstrcmpiW(name.c_str(), L"ApplicationFrameHost.exe") == 0){
        ChildSearch search;
        search.hostPid = pid;
        EnumChildWindows(hwnd, FindChildFromOtherProcess, reinterpret_cast<LPARAM>(&search));
        if (search.foundPid != 0){
            std::wstring childName = fileName(processPath(search.foundPid));
            if (!childName.empty()){
                name = childName;
            }
        }
    }

    if (name.empty()){
        return "unknown";
    }
    return toUtf8(name);
}

uint32_t WinSwitchingWindowEventHandler::takeSwitchCount(){
    uint32_t count = switchCount;
    switchCount = 0;
    return count;
}

uint32_t WinSwitchingWindowEventHandler::takeOpenedCount(){
    uint32_t count = openedCount;
    openedCount = 0;
    return count;
}
