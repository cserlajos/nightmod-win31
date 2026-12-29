/*****************************************************************************
 *  FILE:        NIGHTMOD.H
 *  PROJECT:     Night Mode - Color Scheduler for Windows 3.1x
 *  CREATED:     2026-12-05
 *
 *  DESCRIPTION:
 *      Internal declarations shared by the scheduler's modules: global label
 *      strings, functions and the private quit message.
 *
 *  DEPENDENCIES:
 *      NIGHTLIB.H from the sibling nightlib folder. NIGHTLIB.DLL functions are
 *      imported through NIGHTMOD.DEF rather than an import library.
 *****************************************************************************/

#ifndef NIGHTMOD_H
#define NIGHTMOD_H

#define STRICT
#include <windows.h>
#include "src\resource.h"
#include "..\nightlib\src\nightlib.h"

/* Closes the scheduler without asking, unlike WM_CLOSE. Sent by /unregister. */
#define QUIT_MSG    "NightModeQuit"

extern char g_szWindowTitle[64];
extern char g_szStartPrefix[64];
extern char g_szEndPrefix[64];
extern char g_szUndefinedMsg[256];
extern char g_szQuitConfirmMsg[256];
extern char g_szNightIni[NL_PATH_SIZE];
void EnsureNightIniExists(void);
void LoadI18nLabels(HWND hWnd);
void LoadConfig(HWND hWnd);
void GetMonthSchedule(int monthIdx, int *lpStartHr, int *lpEndHr);

BOOL ValidateNightScheme(HWND hWnd);
void ApplyPalette(BOOL bNight);
void RestoreDayColors(void);

void RegisterNightMode(HINSTANCE hInstance);
void UnregisterNightMode(void);

LRESULT OnCreate(HWND hWnd);
void OnTimer(HWND hWnd, WPARAM wParam);
void OnConfigChanged(HWND hWnd);
void OnSysColorChange(HWND hWnd);
void OnPaint(HWND hWnd);
void OnClose(HWND hWnd);
void OnQuitRequest(HWND hWnd);
void OnDestroy(HWND hWnd);

BOOL RegisterMainWindowClass(HINSTANCE hInstance);
HWND CreateMainWindow(HINSTANCE hInstance);
void ActivateMainWindow(void);
void SetModeIcon(HWND hWnd, BOOL bNight);

extern char g_szStartText[96];
extern char g_szEndText[96];
void ApplyScheduleColor(HWND hWnd);
void ReapplyScheduleColor(HWND hWnd);

#endif
