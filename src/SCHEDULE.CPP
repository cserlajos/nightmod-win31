#include "src\nightmod.h"
#include <dos.h>

char g_szStartText[96]   = "Night start: --:--";
char g_szEndText[96]     = "Night end:   --:--";
static int  g_iCurrentMode      = -1; /* -1 = unknown, 0 = day, 1 = night */

static BOOL IsNightHour(int hour, int startHr, int endHr)
{
    if (startHr <= endHr)
        return (hour >= startHr && hour < endHr);
    return (hour >= startHr || hour < endHr);
}

void ApplyScheduleColor(HWND hWnd)
{
    struct dostime_t dt;
    struct dosdate_t dd;
    int monthIdx;
    int startHr;
    int endHr;
    int wantNight;
    int wantMode;

    EnsureNightIniExists();
    LoadI18nLabels(hWnd);

    _dos_gettime(&dt);
    _dos_getdate(&dd);

    monthIdx = (int)dd.month - 1;
    if (monthIdx < 0 || monthIdx > 11)
        monthIdx = 0;

    GetMonthScheduleFromIni(monthIdx, &startHr, &endHr);

    wsprintf(g_szStartText, "%s %02d:00", g_szStartPrefix, startHr);
    wsprintf(g_szEndText,   "%s %02d:00", g_szEndPrefix, endHr);
    InvalidateRect(hWnd, NULL, TRUE);

    wantNight = IsNightHour((int)dt.hour, startHr, endHr);
    wantMode = wantNight ? 1 : 0;

    if (wantMode == g_iCurrentMode)
        return;

    ApplyPalette(wantNight ? TRUE : FALSE);
    SetModeIcon(hWnd, wantNight);
    g_iCurrentMode = wantMode;
}
