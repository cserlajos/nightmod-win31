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

/*---------------------------------------------------------------------------
 *  Function:   EnsureNightIniExists
 *
 *  Purpose:    Completes NIGHTMOD.INI and looks up its path.
 *
 *  Side Effects:
 *      May write NIGHTMOD.INI and CONTROL.INI; sets g_szNightIni.
 *---------------------------------------------------------------------------*/
void EnsureNightIniExists(void)
{
    NlEnsureIniComplete();
    NlGetIniPath(g_szNightIni, sizeof(g_szNightIni));
}

/*---------------------------------------------------------------------------
 *  Function:   LoadI18nLabels
 *
 *  Purpose:    Loads the scheduler's translated labels.
 *
 *  Parameters:
 *      hWnd  [in]  Window whose title to update, or NULL.
 *
 *  Side Effects:
 *      Overwrites the global label strings.
 *---------------------------------------------------------------------------*/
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

/*---------------------------------------------------------------------------
 *  Function:   LoadConfig
 *
 *  Purpose:    Loads the labels and the 12-month schedule into memory.
 *
 *  Parameters:
 *      hWnd  [in]  Window whose title to update, or NULL.
 *
 *  Side Effects:
 *      Completes NIGHTMOD.INI; overwrites the labels and cached schedule.
 *---------------------------------------------------------------------------*/
void LoadConfig(HWND hWnd)
{
    int m;

    EnsureNightIniExists();
    LoadI18nLabels(hWnd);

    for (m = 0; m < 12; m++)
        NlLoadMonthSchedule(m, &g_CachedSchedule[m].startHr, &g_CachedSchedule[m].endHr);
}

/*---------------------------------------------------------------------------
 *  Function:   GetMonthSchedule
 *
 *  Purpose:    Gets a month's night hours from the cache filled by
 *              LoadConfig().
 *
 *  Parameters:
 *      monthIdx   [in]  Month (0..11; not checked).
 *      lpStartHr  [out] Receives the night start hour.
 *      lpEndHr    [out] Receives the night end hour.
 *---------------------------------------------------------------------------*/
void GetMonthSchedule(int monthIdx, int *lpStartHr, int *lpEndHr)
{
    *lpStartHr = g_CachedSchedule[monthIdx].startHr;
    *lpEndHr   = g_CachedSchedule[monthIdx].endHr;
}
