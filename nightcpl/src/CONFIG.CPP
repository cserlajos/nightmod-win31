/*****************************************************************************
 *  FILE:        CONFIG.CPP
 *  PROJECT:     Night Mode - Color Scheduler for Windows 3.1x
 *  CREATED:     2026-12-23
 *
 *  DESCRIPTION:
 *      Loads and saves the applet's settings, lists the available color
 *      schemes and tells a running scheduler to reload. The scheme list buffer
 *      grows until all names fit, up to 32767 bytes.
 *
 *  DEPENDENCIES:
 *      CONTROL.INI [color schemes] and NIGHTLIB.DLL (NIGHTMOD.INI).
 *****************************************************************************/

#include "src\nightcpl.h"

#define SCHEME_LIST_FIRST_SIZE     1024
#define SCHEME_LIST_MAX_SIZE       32767

/* Returns a double-NUL terminated list of scheme names, to be freed with GlobalFree, or NULL. */
HGLOBAL LoadSchemeNames(void)
{
    long cbNames = SCHEME_LIST_FIRST_SIZE;

    for (;;)
    {
        HGLOBAL hNames = GlobalAlloc(GHND, cbNames);
        int len;

        if (!hNames)
            return NULL;

        len = GetPrivateProfileString("color schemes", NULL, "", (LPSTR)GlobalLock(hNames),
                                      (int)cbNames, "CONTROL.INI");
        GlobalUnlock(hNames);

        if (len < cbNames - 2 || cbNames == SCHEME_LIST_MAX_SIZE)
            return hNames;

        GlobalFree(hNames);
        cbNames *= 2;
        if (cbNames > SCHEME_LIST_MAX_SIZE)
            cbNames = SCHEME_LIST_MAX_SIZE;
    }
}

void LoadSettings(SETTINGS *lpSettings)
{
    int m;

    NlLoadNightScheme(lpSettings->szScheme, sizeof(lpSettings->szScheme));

    for (m = 0; m < 12; m++)
        NlLoadMonthSchedule(m, &lpSettings->startHr[m], &lpSettings->endHr[m]);
}

BOOL SaveSettings(const SETTINGS *lpSettings)
{
    char szNightIni[NL_PATH_SIZE];
    int m;

    NlEnsureIniComplete();
    NlGetIniPath(szNightIni, sizeof(szNightIni));

    if (!WritePrivateProfileString("NightScheme", "Name", lpSettings->szScheme, szNightIni))
        return FALSE;

    for (m = 0; m < 12; m++)
        if (!NlSaveMonthSchedule(m, lpSettings->startHr[m], lpSettings->endHr[m]))
            return FALSE;

    return TRUE;
}

void NotifyScheduler(void)
{
    HWND hWnd = FindWindow(SCHEDULER_CLASS, NULL);
    UINT msg = RegisterWindowMessage(CONFIG_CHANGED_MSG);

    if (hWnd && msg)
        PostMessage(hWnd, msg, 0, 0L);
}
