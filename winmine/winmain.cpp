#include <windows.h>
#include <cstdio>
#include "mainwindow.h"

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow)
{
    // Attach to parent console so we can see log output when run from command line
    if (AttachConsole(ATTACH_PARENT_PROCESS))
    {
        FILE* f = nullptr;
        freopen_s(&f, "CONOUT$", "w", stderr);
    }

    MainWindow window(hInstance);
    if (!window.Create(nCmdShow))
    {
        Log("ERROR") << "Failed to create main window";
        return 1;
    }

    MSG msg = {};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return static_cast<int>(msg.wParam);
}
