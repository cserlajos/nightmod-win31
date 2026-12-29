/*****************************************************************************
 *  FILE:        NIGHTCPL.CPP
 *  PROJECT:     Night Mode - Color Scheduler for Windows 3.1x
 *  CREATED:     2026-12-23
 *
 *  DESCRIPTION:
 *      DLL and Control Panel entry points of the applet. Its name and
 *      description are supplied at run time, so that they can be translated.
 *
 *  DEPENDENCIES:
 *      Control Panel's CPlApplet protocol (<cpl.h>). The built DLL has to be
 *      installed as NIGHTCPL.CPL in the Windows SYSTEM directory.
 *****************************************************************************/

#include "src\nightcpl.h"
#include <string.h>

static HINSTANCE g_hInstance;

static void FillAppletInfo(LPNEWCPLINFO lpInfo)
{
    memset(lpInfo, 0, sizeof(NEWCPLINFO));
    lpInfo->dwSize = sizeof(NEWCPLINFO);
    lpInfo->hIcon  = LoadIcon(g_hInstance, MAKEINTRESOURCE(IDI_MAIN));
    NlLoadLabel(LBL_TITLE, lpInfo->szName, sizeof(lpInfo->szName));
    NlLoadLabel(LBL_DESCRIPTION, lpInfo->szInfo, sizeof(lpInfo->szInfo));
}

extern "C" int FAR PASCAL LibMain(HINSTANCE hInstance, WORD wDataSeg,
                                  WORD cbHeapSize, LPSTR lpszCmdLine)
{
    (void)wDataSeg;
    (void)lpszCmdLine;

    g_hInstance = hInstance;
    if (cbHeapSize > 0)
        UnlockData(0);
    return 1;
}

extern "C" LONG CALLBACK _export CPlApplet(HWND hWndCPl, UINT msg,
                                           LPARAM lParam1, LPARAM lParam2)
{
    (void)lParam1;

    switch (msg)
    {
    case CPL_INIT:
        return TRUE;

    case CPL_GETCOUNT:
        return 1;

    /* CPL_INQUIRE is left unhandled: it only takes fixed string resources, which can't be translated. */
    case CPL_NEWINQUIRE:
        FillAppletInfo((LPNEWCPLINFO)lParam2);
        return 0;

    case CPL_DBLCLK:
        ShowSettingsDialog(g_hInstance, hWndCPl);
        return 0;
    }
    return 0;
}
