/*****************************************************************************
 *  FILE:        NIGHTLIB.H
 *  PROJECT:     Night Mode - Color Scheduler for Windows 3.1x
 *  CREATED:     2026-12-23
 *
 *  DESCRIPTION:
 *      Public interface of NIGHTLIB.DLL, plus the label IDs and names shared
 *      by the scheduler and the Control Panel applet.
 *
 *  DEPENDENCIES:
 *      No import library: each client lists the functions it uses, in upper
 *      case, under IMPORTS in its .DEF file. Define NIGHTLIB_BUILD only when
 *      compiling the DLL itself.
 *****************************************************************************/

#ifndef NIGHTLIB_H
#define NIGHTLIB_H

#ifndef STRICT
#define STRICT
#endif
#include <windows.h>

/* Shared by the Night Mode Scheduler and the Control Panel applet. */
#define SCHEDULER_CLASS     "NightMode31"
#define CONFIG_CHANGED_MSG  "NightModeConfigChanged"

#define NL_PATH_SIZE        144     /* holds the full path of NIGHTMOD.INI */

/* [i18n] labels */
enum {
    LBL_TITLE,
    LBL_NIGHTSTART,
    LBL_NIGHTEND,
    LBL_UNDEFINEDMSG,
    LBL_DESCRIPTION,
    LBL_SCHEMEGROUP,
    LBL_SCHEDULEGROUP,
    LBL_STARTHEADER,
    LBL_ENDHEADER,
    LBL_OK,
    LBL_CANCEL,
    LBL_NOSCHEME,
    LBL_BADHOUR,
    LBL_SAMEHOURS,
    LBL_SAVEFAILED,
    LBL_SCHEMEHINT,
    LBL_SCHEDULEHINT,
    LBL_MONTH,                  /* 12 consecutive entries, January first */
    LBL_QUITCONFIRM = LBL_MONTH + 12,
    LBL_COUNT
};

/*
 * The modules import these by their upper case names, listed in their .DEF files:
 * keep those lists up to date.
 */
#ifdef NIGHTLIB_BUILD
#define NLAPI FAR PASCAL _export
#else
#define NLAPI FAR PASCAL
#endif

extern "C" {

void NLAPI NlGetIniPath(LPSTR lpszBuf, int cbBuf);
/*
 * Gives every missing or empty entry of NIGHTMOD.INI its default, creating the file if needed.
 * The exception is an empty night scheme name, which is kept.
 * A missing file also means a first run, which adds the night schemes to CONTROL.INI.
 */
void NLAPI NlEnsureIniComplete(void);

void NLAPI NlLoadLabel(int nLabel, LPSTR lpszBuf, int cbBuf);

/* Gives the default night scheme if NIGHTMOD.INI names none. */
void NLAPI NlLoadNightScheme(LPSTR lpszBuf, int cbBuf);
void NLAPI NlLoadMonthSchedule(int monthIdx, int FAR *lpStartHr, int FAR *lpEndHr);
BOOL NLAPI NlSaveMonthSchedule(int monthIdx, int startHr, int endHr);

}

#endif
