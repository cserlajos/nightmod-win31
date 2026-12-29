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

/*---------------------------------------------------------------------------
 *  Function:   IsNightModeEntry
 *
 *  Purpose:    Checks whether a run= entry starts Night Mode, from whichever
 *              folder.
 *
 *  Parameters:
 *      lpszEntry  [in]  One entry of the run= line.
 *
 *  Returns:
 *      TRUE if it is a Night Mode entry, otherwise FALSE.
 *---------------------------------------------------------------------------*/
static BOOL IsNightModeEntry(const char *lpszEntry)
{
    const char *lpszName = lpszEntry + lstrlen(lpszEntry);

    while (lpszName > lpszEntry && lpszName[-1] != '\\' && lpszName[-1] != ':')
        lpszName--;

    return lstrcmpi(lpszName, "NIGHTMOD.EXE") == 0 || lstrcmpi(lpszName, "NIGHTMOD") == 0;
}

/*---------------------------------------------------------------------------
 *  Function:   UpdateRunEntry
 *
 *  Purpose:    Removes Night Mode from the run= line of WIN.INI, then appends
 *              a new entry. Other programs on the line are kept.
 *
 *  Parameters:
 *      lpszAdd  [in]  Entry to append, or NULL to only remove.
 *
 *  Side Effects:
 *      Writes WIN.INI, unless the old line may have been cut off or the new
 *      one doesn't fit in RUN_SIZE.
 *---------------------------------------------------------------------------*/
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

/*---------------------------------------------------------------------------
 *  Function:   RegisterNightMode
 *
 *  Purpose:    Makes this executable start with Windows.
 *
 *  Parameters:
 *      hInstance  [in]  Current instance.
 *
 *  Side Effects:
 *      Writes the run= line of WIN.INI.
 *---------------------------------------------------------------------------*/
void RegisterNightMode(HINSTANCE hInstance)
{
    char szSelf[144];

    if (GetModuleFileName(hInstance, szSelf, sizeof(szSelf)) > 0)
        UpdateRunEntry(szSelf);
}

/*---------------------------------------------------------------------------
 *  Function:   UnregisterNightMode
 *
 *  Purpose:    Prepares for uninstalling: stops the scheduler and undoes its
 *              changes to Windows.
 *
 *  Side Effects:
 *      Closes a running scheduler, restores the day colors and removes the
 *      autostart entry.
 *---------------------------------------------------------------------------*/
void UnregisterNightMode(void)
{
    HWND hWnd = FindWindow(SCHEDULER_CLASS, NULL);

    /* Closed first, so that its timer can't bring the night colors back. */
    if (hWnd)
        SendMessage(hWnd, RegisterWindowMessage(QUIT_MSG), 0, 0L);

    RestoreDayColors();
    UpdateRunEntry(NULL);
}
