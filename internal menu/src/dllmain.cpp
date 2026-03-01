#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

#include <thread>
#include <cstdint>
#include "hooks.h"


int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int)
{
    try
    {
        gui::Setup();
        hooks::Setup();
    }
    catch (const std::exception& error)
    {
        MessageBeep(MB_ICONERROR);
        MessageBoxA(
            0,
            error.what(),
            "Hack Error",
            MB_OK | MB_ICONEXCLAMATION
        );

        try { hooks::Destroy(); } catch(...) {}
        try { gui::Destroy(); } catch(...) {}

        return 1;
    }
    while (!(GetAsyncKeyState(VK_END) & 1))
        std::this_thread::sleep_for(std::chrono::milliseconds(50));

    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    hooks::Destroy();
    gui::Destroy();

    return 0;
}

int main()
{
    return WinMain(GetModuleHandle(NULL), nullptr, GetCommandLineA(), SW_SHOWDEFAULT);
}
