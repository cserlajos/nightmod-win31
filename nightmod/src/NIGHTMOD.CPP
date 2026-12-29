/*****************************************************************************
 *  FILE:        NIGHTMOD.CPP
 *  PROJECT:     Night Mode - Color Scheduler for Windows 3.1x
 *  CREATED:     2026-12-05
 *
 *  DESCRIPTION:
 *      Scheduler entry point and message loop. /unregister cleans up and
 *      exits, while /register carries on into normal startup. A second
 *      instance only activates the first one.
 *
 *  DEPENDENCIES:
 *      Single-instance detection relies on the Win16 hPrevInstance argument.
 *****************************************************************************/

#include "src\nightmod.h"

/*---------------------------------------------------------------------------
 *  Function:   WinMain
 *
 *  Purpose:    Scheduler entry point and message loop.
 *
 *  Parameters:
 *      hInstance      [in]  Current instance.
 *      hPrevInstance  [in]  Nonzero if an instance is already running.
 *      lpszCmdLine    [in]  Empty, "/register" or "/unregister".
 *      nCmdShow       [in]  SW_HIDE keeps the window hidden; otherwise it
 *                           starts minimized.
 *
 *  Returns:
 *      Exit code of the message loop, or 0 if it was never entered.
 *
 *  Side Effects:
 *      The switches change autostart. A second instance only activates the
 *      first one.
 *---------------------------------------------------------------------------*/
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
