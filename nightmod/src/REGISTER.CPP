/*****************************************************************************
 *  FILE:        REGISTER.CPP
 *  PROJECT:     Night Mode - Color Scheduler for Windows 3.1x
 *  CREATED:     2026-12-23
 *
 *  DESCRIPTION:
 *      The /register and /unregister command line switches, used by the
 *      installer. Edits the autostart list, keeping other programs' entries,
 *      and leaves it untouched if it may not fit the buffer.
 *
 *  DEPENDENCIES:
 *      WIN.INI [windows] run=, one line shared by all autostarted programs.
 *****************************************************************************/

#include "src\nightmod.h"
#include <string.h>

#define RUN_SIZE        512
#define RUN_SEPARATORS  " ,"

/* TRUE for a run= entry that starts Night Mode, from whichever folder. */
static BOOL IsNightModeEntry(const char *lpszEntry)
{
    const char *lpszName = lpszEntry + lstrlen(lpszEntry);

    while (lpszName > lpszEntry && lpszName[-1] != '\\' && lpszName[-1] != ':')
        lpszName--;

    return lstrcmpi(lpszName, "NIGHTMOD.EXE") == 0 || lstrcmpi(lpszName, "NIGHTMOD") == 0;
}

/*
 * Removes Night Mode from the run= line of WIN.INI, then appends lpszAdd unless it's NULL.
 * The other programs on the line are kept.
 */
static void UpdateRunEntry(const char *lpszAdd)
{
    char szRun[RUN_SIZE];
    char szNew[RUN_SIZE];
    char *lpszEntry;

    /* A value which may have been cut off must not be written back. */
    if (GetProfileString("windows", "run", "", szRun, sizeof(szRun)) >= (int)sizeof(szRun) - 1)
        return;

    szNew[0] = '\0';
    for (lpszEntry = strtok(szRun, RUN_SEPARATORS); lpszEntry;
         lpszEntry = strtok(NULL, RUN_SEPARATORS))
    {
        if (IsNightModeEntry(lpszEntry))
            continue;
        if (szNew[0])
            lstrcat(szNew, " ");
        lstrcat(szNew, lpszEntry);
    }

    if (lpszAdd)
    {
        if (lstrlen(szNew) + lstrlen(lpszAdd) + 2 > (int)sizeof(szNew))
            return;
        if (szNew[0])
            lstrcat(szNew, " ");
        lstrcat(szNew, lpszAdd);
    }

    WriteProfileString("windows", "run", szNew);
}

void RegisterNightMode(HINSTANCE hInstance)
{
    char szSelf[144];

    if (GetModuleFileName(hInstance, szSelf, sizeof(szSelf)) > 0)
        UpdateRunEntry(szSelf);
}

/* Prepares for uninstalling: stops the scheduler and undoes its changes to Windows. */
void UnregisterNightMode(void)
{
    HWND hWnd = FindWindow(SCHEDULER_CLASS, NULL);

    /* Closed first, so that its timer can't bring the night colors back. */
    if (hWnd)
        SendMessage(hWnd, RegisterWindowMessage(QUIT_MSG), 0, 0L);

    RestoreDayColors();
    UpdateRunEntry(NULL);
}
