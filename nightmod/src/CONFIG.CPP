/*****************************************************************************
 *  FILE:        CONFIG.CPP
 *  PROJECT:     Night Mode - Color Scheduler for Windows 3.1x
 *  CREATED:     2026-12-05
 *
 *  DESCRIPTION:
 *      Holds the scheduler's in-memory copy of the translated labels and the
 *      12-month schedule. Both stay unset until LoadConfig runs, and are
 *      refreshed when the applet reports a change.
 *
 *  DEPENDENCIES:
 *      NIGHTLIB.DLL for all label and schedule access to NIGHTMOD.INI.
 *****************************************************************************/

#include "src\nightmod.h"

typedef struct tagMonthSchedule {
    int startHr;
    int endHr;
} MONTHSCHEDULE;

/* Empty until LoadConfig runs on window creation. */
char g_szWindowTitle[64]   = "";
char g_szStartPrefix[64]   = "";
char g_szEndPrefix[64]     = "";
char g_szUndefinedMsg[256] = "";
char g_szQuitConfirmMsg[256] = "";
char g_szNightIni[NL_PATH_SIZE] = "";

static MONTHSCHEDULE g_CachedSchedule[12];

void EnsureNightIniExists(void)
{
    NlEnsureIniComplete();
    NlGetIniPath(g_szNightIni, sizeof(g_szNightIni));
}

void LoadI18nLabels(HWND hWnd)
{
    char szCurTitle[64];

    NlLoadLabel(LBL_TITLE, g_szWindowTitle, sizeof(g_szWindowTitle));
    NlLoadLabel(LBL_NIGHTSTART, g_szStartPrefix, sizeof(g_szStartPrefix));
    NlLoadLabel(LBL_NIGHTEND, g_szEndPrefix, sizeof(g_szEndPrefix));
    NlLoadLabel(LBL_UNDEFINEDMSG, g_szUndefinedMsg, sizeof(g_szUndefinedMsg));
    NlLoadLabel(LBL_QUITCONFIRM, g_szQuitConfirmMsg, sizeof(g_szQuitConfirmMsg));

    if (hWnd)
    {
        GetWindowText(hWnd, szCurTitle, sizeof(szCurTitle));
        if (lstrcmp(szCurTitle, g_szWindowTitle) != 0)
            SetWindowText(hWnd, g_szWindowTitle);
    }
}

void LoadConfig(HWND hWnd)
{
    int m;

    EnsureNightIniExists();
    LoadI18nLabels(hWnd);

    for (m = 0; m < 12; m++)
        NlLoadMonthSchedule(m, &g_CachedSchedule[m].startHr, &g_CachedSchedule[m].endHr);
}

void GetMonthSchedule(int monthIdx, int *lpStartHr, int *lpEndHr)
{
    *lpStartHr = g_CachedSchedule[monthIdx].startHr;
    *lpEndHr   = g_CachedSchedule[monthIdx].endHr;
}
