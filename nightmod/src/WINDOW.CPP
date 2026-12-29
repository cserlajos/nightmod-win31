/*****************************************************************************
 *  FILE:        WINDOW.CPP
 *  PROJECT:     Night Mode - Color Scheduler for Windows 3.1x
 *  CREATED:     2026-12-05
 *
 *  DESCRIPTION:
 *      Main window class, creation (minimized) and message dispatch. The class
 *      icon is swapped to show day or night while the window is minimized.
 *
 *  DEPENDENCIES:
 *      Registered window messages shared with the Control Panel applet
 *      (configuration changed) and the uninstaller (quit).
 *****************************************************************************/

#include "src\nightmod.h"

#define CLIENT_W        300
#define CLIENT_H        72
#define SCREEN_MARGIN   10
#define WND_STYLE       (WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_MINIMIZE)

static char szAppName[] = SCHEDULER_CLASS;
static UINT g_uConfigChangedMsg;
static UINT g_uQuitMsg;

void SetModeIcon(HWND hWnd, BOOL bNight)
{
    HINSTANCE hInst = (HINSTANCE)GetWindowWord(hWnd, GWW_HINSTANCE);

    SetClassWord(hWnd, GCW_HICON,
                 (WORD)LoadIcon(hInst, MAKEINTRESOURCE(bNight ? IDI_NIGHT : IDI_DAY)));
}

LRESULT CALLBACK _export WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (g_uConfigChangedMsg && msg == g_uConfigChangedMsg)
    {
        OnConfigChanged(hWnd);
        return 0;
    }

    if (g_uQuitMsg && msg == g_uQuitMsg)
    {
        OnQuitRequest(hWnd);
        return 0;
    }

    switch (msg)
    {
    case WM_CREATE:
        return OnCreate(hWnd);

    case WM_TIMER:
        OnTimer(hWnd, wParam);
        return 0;

    case WM_SYSCOLORCHANGE:
        OnSysColorChange(hWnd);
        return 0;

    case WM_PAINT:
        OnPaint(hWnd);
        return 0;

    /* Not sent when the Windows session ends, so that stays silent. */
    case WM_CLOSE:
        OnClose(hWnd);
        return 0;

    case WM_DESTROY:
        OnDestroy(hWnd);
        return 0;
    }
    return DefWindowProc(hWnd, msg, wParam, lParam);
}

void ActivateMainWindow(void)
{
    HWND hWnd = FindWindow(szAppName, NULL);
    HWND hActive;

    if (!hWnd)
        return;

    if (IsIconic(hWnd))
        ShowWindow(hWnd, SW_RESTORE);

    /* The window itself is disabled while it shows a message box. */
    hActive = GetLastActivePopup(hWnd);
    BringWindowToTop(hActive);
    SetActiveWindow(hActive);
}

BOOL RegisterMainWindowClass(HINSTANCE hInstance)
{
    WNDCLASS wc;

    g_uConfigChangedMsg = RegisterWindowMessage(CONFIG_CHANGED_MSG);
    g_uQuitMsg = RegisterWindowMessage(QUIT_MSG);

    wc.style         = 0;
    wc.lpfnWndProc   = WndProc;
    wc.cbClsExtra    = 0;
    wc.cbWndExtra    = 0;
    wc.hInstance     = hInstance;
    wc.hIcon         = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_MAIN));
    wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszMenuName  = NULL;
    wc.lpszClassName = szAppName;

    return RegisterClass(&wc);
}

HWND CreateMainWindow(HINSTANCE hInstance)
{
    RECT winRc;
    int cx, cy;

    /* Outer size for a CLIENT_W x CLIENT_H client area, including caption and frame. */
    SetRect(&winRc, 0, 0, CLIENT_W, CLIENT_H);
    AdjustWindowRect(&winRc, WND_STYLE, FALSE);
    cx = winRc.right - winRc.left;
    cy = winRc.bottom - winRc.top;

    /* The window starts minimized; this is where it appears when restored. */
    return CreateWindow(szAppName,
                        g_szWindowTitle,
                        WND_STYLE,
                        GetSystemMetrics(SM_CXSCREEN) - cx - SCREEN_MARGIN,
                        GetSystemMetrics(SM_CYSCREEN) - cy - SCREEN_MARGIN,
                        cx, cy,
                        NULL, NULL, hInstance, NULL);
}
