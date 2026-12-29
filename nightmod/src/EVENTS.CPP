/*****************************************************************************
 *  FILE:        EVENTS.CPP
 *  PROJECT:     Night Mode - Color Scheduler for Windows 3.1x
 *  CREATED:     2026-12-05
 *
 *  DESCRIPTION:
 *      Window message handlers, including the once-a-minute schedule check.
 *      Messages still arrive while a message box is open, so configuration
 *      changes and quit requests are guarded against that re-entrancy.
 *
 *  DEPENDENCIES:
 *      A USER timer, a limited system-wide resource in Windows 3.1: window
 *      creation fails if none is available.
 *****************************************************************************/

#include "src\nightmod.h"

#define ICON_SIZE       32
#define ID_TIMER        1
#define TIMER_MS        60000U  /* 60 seconds (fits in 16-bit UINT) */

static BOOL g_bStarted = FALSE;
static BOOL g_bConfirmingQuit = FALSE;
static BOOL g_bQuitRequested = FALSE;

/*---------------------------------------------------------------------------
 *  Function:   OnPaint
 *
 *  Purpose:    Draws the night start and end times and the application icon.
 *
 *  Parameters:
 *      hWnd  [in]  Main window.
 *---------------------------------------------------------------------------*/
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

/*---------------------------------------------------------------------------
 *  Function:   OnCreate
 *
 *  Purpose:    Handles WM_CREATE: loads the configuration, starts the
 *              schedule timer and applies the colors.
 *
 *  Parameters:
 *      hWnd  [in]  Main window.
 *
 *  Returns:
 *      0 on success, -1 to abort window creation (undefined night scheme or
 *      no timer available).
 *
 *  Side Effects:
 *      May change the system colors.
 *---------------------------------------------------------------------------*/
LRESULT OnCreate(HWND hWnd)
{
    LoadConfig(hWnd);
    if (!ValidateNightScheme(hWnd))
        return -1;

    if (!SetTimer(hWnd, ID_TIMER, TIMER_MS, NULL))
        return -1;
    ApplyScheduleColor(hWnd);
    
    g_bStarted = TRUE;
    return 0;
}

/*---------------------------------------------------------------------------
 *  Function:   OnConfigChanged
 *
 *  Purpose:    Reloads the configuration and reapplies the colors. Ignored
 *              until startup has finished.
 *
 *  Parameters:
 *      hWnd  [in]  Main window.
 *---------------------------------------------------------------------------*/
void OnConfigChanged(HWND hWnd)
{
    /* Can arrive while the startup error box is open; applying colors then would strand them. */
    if (!g_bStarted)
        return;

    LoadConfig(hWnd);
    ReapplyScheduleColor(hWnd);
}

/*---------------------------------------------------------------------------
 *  Function:   OnTimer
 *
 *  Purpose:    Runs the periodic schedule check.
 *
 *  Parameters:
 *      hWnd    [in]  Main window.
 *      wParam  [in]  Timer ID.
 *---------------------------------------------------------------------------*/
void OnTimer(HWND hWnd, WPARAM wParam)
{
    if (wParam == ID_TIMER)
        ApplyScheduleColor(hWnd);
}

/*---------------------------------------------------------------------------
 *  Function:   OnSysColorChange
 *
 *  Purpose:    Repaints the window in the new system colors.
 *
 *  Parameters:
 *      hWnd  [in]  Main window.
 *---------------------------------------------------------------------------*/
void OnSysColorChange(HWND hWnd)
{
    InvalidateRect(hWnd, NULL, TRUE);
}

/*---------------------------------------------------------------------------
 *  Function:   OnClose
 *
 *  Purpose:    Asks for confirmation before quitting, as the window is easily
 *              closed by accident.
 *
 *  Parameters:
 *      hWnd  [in]  Main window.
 *
 *  Side Effects:
 *      Destroys the window on Yes, or if OnQuitRequest() was called while
 *      asking.
 *---------------------------------------------------------------------------*/
void OnClose(HWND hWnd)
{
    int nAnswer;

    if (g_bConfirmingQuit)
        return;

    g_bConfirmingQuit = TRUE;
    nAnswer = MessageBox(hWnd, g_szQuitConfirmMsg, g_szWindowTitle,
                         MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON2);
    g_bConfirmingQuit = FALSE;

    if (nAnswer == IDYES || g_bQuitRequested)
        DestroyWindow(hWnd);
}

/*---------------------------------------------------------------------------
 *  Function:   OnQuitRequest
 *
 *  Purpose:    Handles the uninstaller's QUIT_MSG: closes the scheduler
 *              without asking the user.
 *
 *  Parameters:
 *      hWnd  [in]  Main window.
 *
 *  Side Effects:
 *      Destroys the window. If the quit question is open, dismisses it and
 *      leaves that to OnClose().
 *---------------------------------------------------------------------------*/
void OnQuitRequest(HWND hWnd)
{
    if (g_bConfirmingQuit)
    {
        /*
         * Dismisses the question, after which OnClose destroys the window. The answer is posted,
         * as a sent message wouldn't wake the message box's loop to make it exit.
         */
        g_bQuitRequested = TRUE;
        PostMessage(GetLastActivePopup(hWnd), WM_COMMAND, IDNO, 0L);
    }
    else
        DestroyWindow(hWnd);
}

/*---------------------------------------------------------------------------
 *  Function:   OnDestroy
 *
 *  Purpose:    Stops the timer and ends the message loop.
 *
 *  Parameters:
 *      hWnd  [in]  Main window.
 *---------------------------------------------------------------------------*/
void OnDestroy(HWND hWnd)
{
    KillTimer(hWnd, ID_TIMER);
    PostQuitMessage(0);
}
