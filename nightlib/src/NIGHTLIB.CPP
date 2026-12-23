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
