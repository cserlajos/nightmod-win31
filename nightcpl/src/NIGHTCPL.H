#ifndef NIGHTCPL_H
#define NIGHTCPL_H

#define STRICT
#include <windows.h>
#include <cpl.h>
#include "src\resource.h"

#define SCHEME_NAME_SIZE    33      /* Control Panel allows 32 characters */
#define LABEL_SIZE          128

/* Both must match the Night Mode Scheduler application. */
#define SCHEDULER_CLASS     "NightMode31"
#define CONFIG_CHANGED_MSG  "NightModeConfigChanged"

enum {
    LBL_TITLE,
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
    LBL_COUNT = LBL_MONTH + 12
};

typedef struct tagSettings {
    char szScheme[SCHEME_NAME_SIZE];
    int startHr[12];
    int endHr[12];
} SETTINGS;

void AddMissingLabels(void);
void LoadLabel(int nLabel, char *lpszBuf, int cbBuf);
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
