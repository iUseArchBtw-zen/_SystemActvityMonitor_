#include "platform/windows/WinIdleDetector.h"
#include "platform/windows/WinUserActivity.h"
#include <windows.h>

uint32_t WinIdleDetector::getIdleSeconds(){
    DWORD lastInput = 0;

    if (useractivity::hasData()){
        lastInput = useractivity::getLastInputTick();
    }
    else{
        LASTINPUTINFO info;
        info.cbSize = sizeof(info);
        if (!GetLastInputInfo(&info)){
            return 0;
        }
        lastInput = info.dwTime;
    }

    DWORD idleMs = GetTickCount() - lastInput;
    return idleMs / 1000;
}
