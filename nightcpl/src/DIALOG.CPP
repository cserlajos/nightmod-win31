/*****************************************************************************
 *  FILE:        DIALOG.CPP
 *  PROJECT:     Night Mode - Color Scheduler for Windows 3.1x
 *  CREATED:     2026-12-23
 *
 *  DESCRIPTION:
 *      Sets up and runs the settings dialog. Hour fields are subclassed to
 *      reject invalid input, as Windows 3.1 has no numeric edit style.
 *
 *  DEPENDENCIES:
 *      Dialog template in NIGHTCPL.RC, using the custom arrow control from
 *      SPIN.CPP: its class must be registered before the dialog is created.
 *****************************************************************************/

#include "src\nightcpl.h"

static void AddSchemeNames(HWND hCombo, HGLOBAL hNames)
{
    LPSTR p;

    for (p = (LPSTR)GlobalLock(hNames); *p; p += lstrlen(p) + 1)
        if (lstrlen(p) < SCHEME_NAME_SIZE)
            SendMessage(hCombo, CB_ADDSTRING, 0, (LPARAM)p);

    GlobalUnlock(hNames);
}

/* Fills the list and selects the current scheme, or nothing if it doesn't exist. */
void InitSchemeList(HWND hDlg, int nId, const char *lpszCurrent)
{
    HWND hCombo = GetDlgItem(hDlg, nId);
    HGLOBAL hNames = LoadSchemeNames();

    if (hNames)
    {
        AddSchemeNames(hCombo, hNames);
        GlobalFree(hNames);
    }

    SendMessage(hCombo, CB_SETCURSEL,
                (WPARAM)SendMessage(hCombo, CB_FINDSTRINGEXACT, (WPARAM)-1,
                                    (LPARAM)lpszCurrent),
                0L);
}

/* All hour fields are edit controls, so they share one original window procedure. */
static WNDPROC g_lpfnEditProc;

/* Windows 3.1 has no numeric edit style: undo any input which doesn't leave an hour or an empty field. */
LRESULT CALLBACK _export HourEditProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    char szOld[8];
    DWORD dwSel;
    LRESULT lResult;
    int hour;

    if (msg != WM_CHAR && msg != WM_PASTE && msg != WM_UNDO && msg != EM_UNDO)
        return CallWindowProc(g_lpfnEditProc, hWnd, msg, wParam, lParam);

    GetWindowText(hWnd, szOld, sizeof(szOld));
    dwSel = (DWORD)SendMessage(hWnd, EM_GETSEL, 0, 0L);
    lResult = CallWindowProc(g_lpfnEditProc, hWnd, msg, wParam, lParam);

    if (GetWindowTextLength(hWnd) > 0
        && !GetHour(GetParent(hWnd), GetDlgCtrlID(hWnd), &hour))
    {
        SetWindowText(hWnd, szOld);
        SendMessage(hWnd, EM_SETSEL, 0, (LPARAM)dwSel);
        MessageBeep(0);
    }
    return lResult;
}

void InitHourField(HWND hDlg, int nId, int hour)
{
    HWND hEdit = GetDlgItem(hDlg, nId);
    RECT rc;
    POINT pt;

    /*
     * Dialog units round differently from column to column, so place the arrows in pixels:
     * their left border lies on the right border of the field, giving a single line.
     */
    GetWindowRect(hEdit, &rc);
    pt.x = rc.right - 1;
    pt.y = rc.top;
    ScreenToClient(hDlg, &pt);
    SetWindowPos(GetDlgItem(hDlg, nId + IDC_SPIN_OFFSET), NULL, pt.x, pt.y, 0, 0,
                 SWP_NOSIZE | SWP_NOZORDER);

    SendMessage(hEdit, EM_LIMITTEXT, 2, 0L);
    SetDlgItemInt(hDlg, nId, hour, FALSE);
    g_lpfnEditProc = (WNDPROC)SetWindowLong(hEdit, GWL_WNDPROC,
                                            (LONG)(FARPROC)HourEditProc);
}

BOOL CALLBACK _export SettingsDlgProc(HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_INITDIALOG:
        OnInitDialog(hDlg);
        return TRUE;

    case WM_VSCROLL:
        OnVScroll(hDlg, wParam, lParam);
        return TRUE;

    case WM_COMMAND:
        return OnCommand(hDlg, wParam);
    }
    return FALSE;
}

void ShowSettingsDialog(HINSTANCE hInstance, HWND hWndParent)
{
    /* Windows 3.1 keeps a DLL's window classes after unloading it, so unregister explicitly. */
    if (!RegisterSpinClass(hInstance))
        return;

    DialogBox(hInstance, MAKEINTRESOURCE(IDD_SETTINGS), hWndParent,
              (DLGPROC)SettingsDlgProc);
    UnregisterClass(SPIN_CLASS, hInstance);
}
