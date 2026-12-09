#include "platform/windows/WinUserActivity.h"
#include <windows.h>

namespace{
    bool hasInput = false;
    DWORD lastInputTick = 0;
}

namespace useractivity{

void markInput(){
    lastInputTick = GetTickCount();
    hasInput = true;
}

bool hasData(){
    return hasInput;
}

uint32_t getLastInputTick(){
    return lastInputTick;
}

}
