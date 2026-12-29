/*****************************************************************************
 *  FILE:        NIGHTCPL.H
 *  PROJECT:     Night Mode - Color Scheduler for Windows 3.1x
 *  CREATED:     2026-12-23
 *
 *  DESCRIPTION:
 *      Internal declarations of the Control Panel applet, including the
 *      SETTINGS structure edited by its dialog.
 *
 *  DEPENDENCIES:
 *      <cpl.h> and NIGHTLIB.H from the sibling nightlib folder. NIGHTLIB.DLL
 *      functions are imported through NIGHTCPL.DEF.
 *****************************************************************************/

#ifndef NIGHTCPL_H
#define NIGHTCPL_H

#define STRICT
#include <windows.h>
#include <cpl.h>
#include "src\resource.h"
#include "..\nightlib\src\nightlib.h"

#define SCHEME_NAME_SIZE    33      /* Control Panel allows 32 characters */
#define LABEL_SIZE          128

typedef struct tagSettings {
    char szScheme[SCHEME_NAME_SIZE];
    int startHr[12];
    int endHr[12];
} SETTINGS;

void LoadSettings(SETTINGS *lpSettings);
BOOL SaveSettings(const SETTINGS *lpSettings);
void NotifyScheduler(void);
HGLOBAL LoadSchemeNames(void);

void ShowSettingsDialog(HINSTANCE hInstance, HWND hWndParent);
void InitHourField(HWND hDlg, int nId, int hour);
void InitSchemeList(HWND hDlg, int nId, const char *lpszCurrent);

/* HELPERS.CPP */
BOOL GetHour(HWND hDlg, int nId, int *lpHour);
void FocusField(HWND hDlg, int nId);
void SetDlgItemLabel(HWND hDlg, int nId, int nLabel);
void CenterOnScreen(HWND hDlg);
void ShowError(HWND hDlg, int nId, int nMsgLabel, int monthIdx);

void OnInitDialog(HWND hDlg);
void OnVScroll(HWND hDlg, WPARAM wParam, LPARAM lParam);
BOOL OnCommand(HWND hDlg, WPARAM wParam);

#define SPIN_CLASS          "NightSpin"     /* also named in NIGHTCPL.RC */

BOOL RegisterSpinClass(HINSTANCE hInstance);

#endif
