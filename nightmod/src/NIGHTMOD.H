#ifndef NIGHTMOD_H
#define NIGHTMOD_H

#define STRICT
#include <windows.h>
#include "src\resource.h"

#define CONFIG_CHANGED_MSG  "NightModeConfigChanged"

extern char g_szWindowTitle[64];
extern char g_szStartPrefix[64];
extern char g_szEndPrefix[64];
extern char g_szUndefinedMsg[256];
extern char g_szNightIni[144];
void EnsureNightIniExists(void);
void LoadI18nLabels(HWND hWnd);
void LoadConfig(HWND hWnd);
void GetMonthSchedule(int monthIdx, int *lpStartHr, int *lpEndHr);

BOOL ValidateNightScheme(HWND hWnd);
void ApplyPalette(BOOL bNight);

LRESULT OnCreate(HWND hWnd);
void OnTimer(HWND hWnd, WPARAM wParam);
void OnConfigChanged(HWND hWnd);
void OnSysColorChange(HWND hWnd);
void OnPaint(HWND hWnd);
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
