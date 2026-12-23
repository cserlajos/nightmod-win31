#include "src\nightmod.h"

#define ICON_SIZE       32
#define ID_TIMER        1
#define TIMER_MS        60000U  /* 60 seconds (fits in 16-bit UINT) */

static BOOL g_bStarted = FALSE;

void OnPaint(HWND hWnd)
{
    PAINTSTRUCT ps;
    HDC hdc;
    TEXTMETRIC tm;
    RECT rc;
    int lineH;

    hdc = BeginPaint(hWnd, &ps);
    SetTextColor(hdc, GetSysColor(COLOR_WINDOWTEXT));
    SetBkColor(hdc, GetSysColor(COLOR_WINDOW));
    GetTextMetrics(hdc, &tm);
    lineH = tm.tmHeight + tm.tmExternalLeading;

    TextOut(hdc, 16, 16, g_szStartText, lstrlen(g_szStartText));
    TextOut(hdc, 16, 16 + lineH + 6, g_szEndText, lstrlen(g_szEndText));

    GetClientRect(hWnd, &rc);
    DrawIcon(hdc, rc.right - 16 - ICON_SIZE, (rc.bottom - ICON_SIZE) / 2,
             LoadIcon((HINSTANCE)GetWindowWord(hWnd, GWW_HINSTANCE), MAKEINTRESOURCE(IDI_MAIN)));

    EndPaint(hWnd, &ps);
}

/* Returns -1 to abort window creation. */
LRESULT OnCreate(HWND hWnd)
{
    LoadConfig(hWnd);
    if (!ValidateNightScheme(hWnd))
        return -1;

    ApplyScheduleColor(hWnd);
    if (!SetTimer(hWnd, ID_TIMER, TIMER_MS, NULL))
        return -1;
    g_bStarted = TRUE;
    return 0;
}

void OnConfigChanged(HWND hWnd)
{
    /* Can arrive while the startup error box is open; applying colors then would strand them. */
    if (!g_bStarted)
        return;

    LoadConfig(hWnd);
    ReapplyScheduleColor(hWnd);
}

void OnTimer(HWND hWnd, WPARAM wParam)
{
    if (wParam == ID_TIMER)
        ApplyScheduleColor(hWnd);
}

void OnSysColorChange(HWND hWnd)
{
    InvalidateRect(hWnd, NULL, TRUE);
}

void OnDestroy(HWND hWnd)
{
    KillTimer(hWnd, ID_TIMER);
    PostQuitMessage(0);
}
