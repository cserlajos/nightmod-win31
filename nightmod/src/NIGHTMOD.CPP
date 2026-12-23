#include "src\nightmod.h"

int PASCAL WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                   LPSTR lpszCmdLine, int nCmdShow)
{
    HWND hWnd;
    MSG msg;

    while (*lpszCmdLine == ' ')
        lpszCmdLine++;

    if (lstrcmpi(lpszCmdLine, "/unregister") == 0)
    {
        UnregisterNightMode();
        return 0;
    }

    /* Carries on to start the scheduler, so the installer can launch it in the same step. */
    if (lstrcmpi(lpszCmdLine, "/register") == 0)
        RegisterNightMode(hInstance);

    if (hPrevInstance)
    {
        ActivateMainWindow();
        return 0;
    }

    if (!RegisterMainWindowClass(hInstance))
        return 0;

    hWnd = CreateMainWindow(hInstance);
    if (!hWnd)
        return 0;

    ShowWindow(hWnd, nCmdShow == SW_HIDE ? SW_HIDE : SW_SHOWMINNOACTIVE);
    UpdateWindow(hWnd);

    while (GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return (int)msg.wParam;
}
