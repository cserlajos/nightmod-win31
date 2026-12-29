/*****************************************************************************
 *  FILE:        SCHEDULE.CPP
 *  PROJECT:     Night Mode - Color Scheduler for Windows 3.1x
 *  CREATED:     2026-12-05
 *
 *  DESCRIPTION:
 *      Decides between day and night from the current month's hours, which may
 *      wrap past midnight. Colors are applied only when the mode changes, so
 *      the periodic check doesn't overwrite manual color edits.
 *
 *  DEPENDENCIES:
 *      DOS date and time via <dos.h>.
 *****************************************************************************/

#include "src\nightmod.h"
#include <dos.h>

char g_szStartText[96]         = "Night start: --:--";
char g_szEndText[96]           = "Night end:   --:--";
static int g_iCurrentMode      = -1; /* -1 = unknown, 0 = day, 1 = night */

/*---------------------------------------------------------------------------
 *  Function:   IsNightHour
 *
 *  Purpose:    Checks whether an hour lies in the night, which runs from
 *              startHr up to, not including, endHr and may wrap past
 *              midnight.
 *
 *  Parameters:
 *      hour     [in]  Hour to check (0..23).
 *      startHr  [in]  Night start hour.
 *      endHr    [in]  Night end hour.
 *
 *  Returns:
 *      TRUE for a night hour, otherwise FALSE.
 *---------------------------------------------------------------------------*/
static BOOL IsNightHour(int hour, int startHr, int endHr)
{
    if (startHr <= endHr)
        return (hour >= startHr && hour < endHr);
    return (hour >= startHr || hour < endHr);
}

/*---------------------------------------------------------------------------
 *  Function:   GetCurrentSchedule
 *
 *  Purpose:    Gets the night hours of the current month.
 *
 *  Parameters:
 *      lpStartHr  [out] Receives the night start hour.
 *      lpEndHr    [out] Receives the night end hour.
 *---------------------------------------------------------------------------*/
static void GetCurrentSchedule(int *lpStartHr, int *lpEndHr)
{
    struct dosdate_t dd;
    int monthIdx;

    _dos_getdate(&dd);
    monthIdx = (int)dd.month - 1;
    if (monthIdx < 0 || monthIdx > 11)
        monthIdx = 0;

    GetMonthSchedule(monthIdx, lpStartHr, lpEndHr);
}

/*---------------------------------------------------------------------------
 *  Function:   IsNightNow
 *
 *  Purpose:    Checks whether the current DOS time is in the night.
 *
 *  Parameters:
 *      startHr  [in]  Night start hour.
 *      endHr    [in]  Night end hour.
 *
 *  Returns:
 *      1 at night, 0 by day.
 *---------------------------------------------------------------------------*/
static int IsNightNow(int startHr, int endHr)
{
    struct dostime_t dt;

    _dos_gettime(&dt);
    return IsNightHour((int)dt.hour, startHr, endHr) ? 1 : 0;
}

/*---------------------------------------------------------------------------
 *  Function:   ApplyScheduleColor
 *
 *  Purpose:    Applies the colors and icon that fit the current time, only
 *              if the mode has changed, so manual color edits survive.
 *
 *  Parameters:
 *      hWnd  [in]  Main window.
 *
 *  Side Effects:
 *      Updates the displayed times and repaints the window.
 *---------------------------------------------------------------------------*/
void ApplyScheduleColor(HWND hWnd)
{
    int startHr;
    int endHr;
    int wantMode;

    GetCurrentSchedule(&startHr, &endHr);
    wantMode = IsNightNow(startHr, endHr);

    if (wantMode != g_iCurrentMode)
    {
        ApplyPalette(wantMode ? TRUE : FALSE);
        SetModeIcon(hWnd, wantMode);
        g_iCurrentMode = wantMode;
    }

    wsprintf(g_szStartText, "%s %02d:00", g_szStartPrefix, startHr);
    wsprintf(g_szEndText,   "%s %02d:00", g_szEndPrefix, endHr);
    InvalidateRect(hWnd, NULL, TRUE);
}

/*---------------------------------------------------------------------------
 *  Function:   ReapplyScheduleColor
 *
 *  Purpose:    Like ApplyScheduleColor(), but applies the colors even if the
 *              mode hasn't changed.
 *
 *  Parameters:
 *      hWnd  [in]  Main window.
 *---------------------------------------------------------------------------*/
void ReapplyScheduleColor(HWND hWnd)
{
    g_iCurrentMode = -1;
    ApplyScheduleColor(hWnd);
}
