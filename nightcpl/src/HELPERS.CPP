/*****************************************************************************
 *  FILE:        HELPERS.CPP
 *  PROJECT:     Night Mode - Color Scheduler for Windows 3.1x
 *  CREATED:     2026-12-23
 *
 *  DESCRIPTION:
 *      Dialog utilities: hour parsing, focus handling, translated captions,
 *      centering and error messages.
 *
 *  DEPENDENCIES:
 *      NIGHTLIB.DLL for translated labels.
 *****************************************************************************/

#include "src\nightcpl.h"

/*---------------------------------------------------------------------------
 *  Function:   GetHour
 *
 *  Purpose:    Reads an hour field.
 *
 *  Parameters:
 *      hDlg    [in]  Dialog.
 *      nId     [in]  ID of the edit field.
 *      lpHour  [out] Receives the hour; unchanged on failure.
 *
 *  Returns:
 *      TRUE if the field holds a number from 0 to 23, otherwise FALSE.
 *---------------------------------------------------------------------------*/
BOOL GetHour(HWND hDlg, int nId, int *lpHour)
{
    BOOL bNumber;
    UINT hour = GetDlgItemInt(hDlg, nId, &bNumber, FALSE);

    if (!bNumber || hour > 23)
        return FALSE;

    *lpHour = (int)hour;
    return TRUE;
}

/*---------------------------------------------------------------------------
 *  Function:   FocusField
 *
 *  Purpose:    Focuses a dialog control and selects its text, if it has any.
 *
 *  Parameters:
 *      hDlg  [in]  Dialog.
 *      nId   [in]  ID of the control.
 *---------------------------------------------------------------------------*/
void FocusField(HWND hDlg, int nId)
{
    HWND hField = GetDlgItem(hDlg, nId);

    SendMessage(hDlg, WM_NEXTDLGCTL, (WPARAM)hField, 1L);
    if (SendMessage(hField, WM_GETDLGCODE, 0, 0L) & DLGC_HASSETSEL)
        SendMessage(hField, EM_SETSEL, 0, MAKELPARAM(0, 32767));
}

/*---------------------------------------------------------------------------
 *  Function:   SetDlgItemLabel
 *
 *  Purpose:    Sets a control's caption to a translated label.
 *
 *  Parameters:
 *      hDlg    [in]  Dialog.
 *      nId     [in]  ID of the control.
 *      nLabel  [in]  LBL_ index of the label.
 *---------------------------------------------------------------------------*/
void SetDlgItemLabel(HWND hDlg, int nId, int nLabel)
{
    char szLabel[LABEL_SIZE];

    NlLoadLabel(nLabel, szLabel, sizeof(szLabel));
    SetDlgItemText(hDlg, nId, szLabel);
}

/*---------------------------------------------------------------------------
 *  Function:   CenterOnScreen
 *
 *  Purpose:    Centers a dialog on the screen, keeping it visible regardless
 *              of where Control Panel is.
 *
 *  Parameters:
 *      hDlg  [in]  Dialog to move.
 *---------------------------------------------------------------------------*/
void CenterOnScreen(HWND hDlg)
{
    RECT rc;
    int x;
    int y;

    GetWindowRect(hDlg, &rc);
    x = (GetSystemMetrics(SM_CXSCREEN) - (rc.right - rc.left)) / 2;
    y = (GetSystemMetrics(SM_CYSCREEN) - (rc.bottom - rc.top)) / 2;
    if (x < 0) x = 0;
    if (y < 0) y = 0;
    SetWindowPos(hDlg, NULL, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
}

/*---------------------------------------------------------------------------
 *  Function:   ShowError
 *
 *  Purpose:    Shows an error message, then focuses the field at fault.
 *
 *  Parameters:
 *      hDlg       [in]  Dialog.
 *      nId        [in]  ID of the field to focus.
 *      nMsgLabel  [in]  LBL_ index of the message.
 *      monthIdx   [in]  Month (0..11) to prefix the message with, or -1.
 *---------------------------------------------------------------------------*/
void ShowError(HWND hDlg, int nId, int nMsgLabel, int monthIdx)
{
    char szTitle[LABEL_SIZE];
    char szMsg[LABEL_SIZE];
    char szText[2 * LABEL_SIZE + 4];

    NlLoadLabel(LBL_TITLE, szTitle, sizeof(szTitle));
    NlLoadLabel(nMsgLabel, szMsg, sizeof(szMsg));

    if (monthIdx >= 0)
    {
        char szMonth[LABEL_SIZE];

        NlLoadLabel(LBL_MONTH + monthIdx, szMonth, sizeof(szMonth));
        wsprintf(szText, "%s: %s", szMonth, szMsg);
    }
    else
    {
        lstrcpyn(szText, szMsg, sizeof(szText));
    }

    MessageBox(hDlg, szText, szTitle, MB_OK | MB_ICONEXCLAMATION);
    FocusField(hDlg, nId);
}
