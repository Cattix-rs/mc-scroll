// dllmain.cpp : Defines the entry point for the DLL application.
#include "pch.h"

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  ul_reason_for_call,
                       LPVOID lpReserved
                     )
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}
 
 
 
#include <atomic>
std::atomic<bool> isscrolling = false;

int interval = 0;

HANDLE scrolling = nullptr;



DWORD WINAPI mc_random_placer(LPVOID parameterName)
{
    while ( isscrolling)
    {
        INPUT myEvent = { 0 };
        myEvent.type = INPUT_MOUSE;
        myEvent.mi.mouseData = WHEEL_DELTA;
        myEvent.mi.dwFlags = MOUSEEVENTF_WHEEL;
        SendInput(1,&myEvent,sizeof(INPUT));
        Sleep(100);
    }
    return 0; 
}

extern "C" __declspec(dllexport) void startscrolling()
{
	if (isscrolling != true)
	{
        isscrolling = true;
        scrolling = CreateThread(nullptr, 0, mc_random_placer, nullptr, 0, nullptr);
	}
    else 
    {
    }
   
}

extern "C" __declspec(dllexport) void stopscrolling()
{
	if (isscrolling !=false)
	{
        isscrolling = false;
        WaitForSingleObject( scrolling, INFINITE);
        CloseHandle(scrolling);
	}
}
//test