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

/*---------------------------------------------------------------------------
 *  Function:   AddSchemeNames
 *
 *  Purpose:    Adds scheme names to a combo box, skipping any too long to
 *              fit in SCHEME_NAME_SIZE.
 *
 *  Parameters:
 *      hCombo  [in]  Combo box to fill.
 *      hNames  [in]  Double-NUL terminated list of names.
 *---------------------------------------------------------------------------*/
static void AddSchemeNames(HWND hCombo, HGLOBAL hNames)
{
    LPSTR p;

    for (p = (LPSTR)GlobalLock(hNames); *p; p += lstrlen(p) + 1)
        if (lstrlen(p) < SCHEME_NAME_SIZE)
            SendMessage(hCombo, CB_ADDSTRING, 0, (LPARAM)p);

    GlobalUnlock(hNames);
}

/*---------------------------------------------------------------------------
 *  Function:   InitSchemeList
 *
 *  Purpose:    Fills the scheme list and selects the current scheme.
 *
 *  Parameters:
 *      hDlg         [in]  Settings dialog.
 *      nId          [in]  ID of the combo box.
 *      lpszCurrent  [in]  Scheme to select; nothing is selected if it
 *                         doesn't exist.
 *---------------------------------------------------------------------------*/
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

/*---------------------------------------------------------------------------
 *  Function:   HourEditProc
 *
 *  Purpose:    Subclass procedure of the hour fields. Windows 3.1 has no
 *              numeric edit style, so it undoes any input which doesn't
 *              leave an hour or an empty field.
 *
 *  Parameters:
 *      hWnd    [in]  Hour field.
 *      msg     [in]  Message.
 *      wParam  [in]  Message parameter.
 *      lParam  [in]  Message parameter.
 *
 *  Returns:
 *      Result of the original edit window procedure.
 *
 *  Side Effects:
 *      Restores the previous text and selection, and beeps, on bad input.
 *---------------------------------------------------------------------------*/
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

/*---------------------------------------------------------------------------
 *  Function:   InitHourField
 *
 *  Purpose:    Sets up an hour field and places its arrow control.
 *
 *  Parameters:
 *      hDlg  [in]  Settings dialog.
 *      nId   [in]  ID of the edit field.
 *      hour  [in]  Initial value.
 *
 *  Side Effects:
 *      Subclasses the field with HourEditProc() and stores the original
 *      procedure in g_lpfnEditProc.
 *---------------------------------------------------------------------------*/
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

/*---------------------------------------------------------------------------
 *  Function:   SettingsDlgProc
 *
 *  Purpose:    Dialog procedure of the settings dialog.
 *
 *  Parameters:
 *      hDlg    [in]  Dialog.
 *      msg     [in]  Message.
 *      wParam  [in]  Message parameter.
 *      lParam  [in]  Message parameter.
 *
 *  Returns:
 *      TRUE if the message was handled, otherwise FALSE.
 *---------------------------------------------------------------------------*/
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

/*---------------------------------------------------------------------------
 *  Function:   ShowSettingsDialog
 *
 *  Purpose:    Runs the modal settings dialog. Does nothing if the arrow
 *              control class can't be registered.
 *
 *  Parameters:
 *      hInstance   [in]  Instance of the applet DLL.
 *      hWndParent  [in]  Owner window.
 *
 *  Side Effects:
 *      Registers SPIN_CLASS for the lifetime of the dialog.
 *---------------------------------------------------------------------------*/
void ShowSettingsDialog(HINSTANCE hInstance, HWND hWndParent)
{
    /* Windows 3.1 keeps a DLL's window classes after unloading it, so unregister explicitly. */
    if (!RegisterSpinClass(hInstance))
        return;

    DialogBox(hInstance, MAKEINTRESOURCE(IDD_SETTINGS), hWndParent,
              (DLGPROC)SettingsDlgProc);
    UnregisterClass(SPIN_CLASS, hInstance);
}
