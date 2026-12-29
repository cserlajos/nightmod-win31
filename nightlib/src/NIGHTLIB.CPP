/*****************************************************************************
 *  FILE:        NIGHTLIB.CPP
 *  PROJECT:     Night Mode - Color Scheduler for Windows 3.1x
 *  CREATED:     2026-12-23
 *
 *  DESCRIPTION:
 *      Win16 entry point of NIGHTLIB.DLL. It deliberately does nothing beyond
 *      unlocking the data segment.
 *
 *  DEPENDENCIES:
 *      Called by the Windows loader through the compiler's DLL startup code.
 *****************************************************************************/

#define NIGHTLIB_BUILD
#include "src\nightlib.h"

/* Loaded along with Control Panel, so there must be no file access here. */
extern "C" int FAR PASCAL LibMain(HINSTANCE hInstance, WORD wDataSeg,
                                  WORD cbHeapSize, LPSTR lpszCmdLine)
{
    (void)hInstance;
    (void)wDataSeg;
    (void)lpszCmdLine;

    if (cbHeapSize > 0)
        UnlockData(0);
    return 1;
}
