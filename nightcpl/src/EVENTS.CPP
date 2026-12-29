/*****************************************************************************
 *  FILE:        EVENTS.CPP
 *  PROJECT:     Night Mode - Color Scheduler for Windows 3.1x
 *  CREATED:     2026-12-23
 *
 *  DESCRIPTION:
 *      Settings dialog handlers for initialization, the hour arrows and the
 *      buttons. OK validates every field before anything is written.
 *
 *  DEPENDENCIES:
 *      NIGHTLIB.DLL for translated labels. The arrows report clicks as
 *      WM_VSCROLL, and control IDs follow the offsets in RESOURCE.H.
 *****************************************************************************/

#include "src\nightcpl.h"

/*---------------------------------------------------------------------------
 *  Function:   OnOk
 *
 *  Purpose:    Validates every field before writing anything, then saves.
 *
 *  Parameters:
 *      hDlg  [in]  Settings dialog.
 *
 *  Returns:
 *      TRUE if saved, FALSE to keep the dialog open.
 *
 *  Side Effects:
 *      Saves the settings and notifies the scheduler, or shows an error
 *      and focuses the offending field.
 *---------------------------------------------------------------------------*/
static BOOL OnOk(HWND hDlg)
{
    SETTINGS settings;
    int m;

    GetDlgItemText(hDlg, IDC_SCHEMENAME, settings.szScheme, sizeof(settings.szScheme));
    if (!settings.szScheme[0])
    {
        ShowError(hDlg, IDC_SCHEMENAME, LBL_NOSCHEME, -1);
        return FALSE;
    }

    for (m = 0; m < 12; m++)
    {
        if (!GetHour(hDlg, IDC_START_BASE + m, &settings.startHr[m]))
        {
            ShowError(hDlg, IDC_START_BASE + m, LBL_BADHOUR, m);
            return FALSE;
        }
        if (!GetHour(hDlg, IDC_END_BASE + m, &settings.endHr[m]))
        {
            ShowError(hDlg, IDC_END_BASE + m, LBL_BADHOUR, m);
            return FALSE;
        }
        if (settings.startHr[m] == settings.endHr[m])
        {
            ShowError(hDlg, IDC_END_BASE + m, LBL_SAMEHOURS, m);
            return FALSE;
        }
    }

    if (!SaveSettings(&settings))
    {
        ShowError(hDlg, IDC_SCHEMENAME, LBL_SAVEFAILED, -1);
        return FALSE;
    }

    NotifyScheduler();
    return TRUE;
}

/*---------------------------------------------------------------------------
 *  Function:   OnInitDialog
 *
 *  Purpose:    Translates the captions, fills in the current settings and
 *              centers the dialog.
 *
 *  Parameters:
 *      hDlg  [in]  Settings dialog.
 *
 *  Side Effects:
 *      Completes NIGHTMOD.INI and subclasses the hour fields.
 *---------------------------------------------------------------------------*/
void OnInitDialog(HWND hDlg)
{
    SETTINGS settings;
    char szTitle[LABEL_SIZE];
    int m;

    NlEnsureIniComplete();
    NlLoadLabel(LBL_TITLE, szTitle, sizeof(szTitle));
    SetWindowText(hDlg, szTitle);
    SetDlgItemLabel(hDlg, IDC_SCHEMEGROUP, LBL_SCHEMEGROUP);
    SetDlgItemLabel(hDlg, IDC_SCHEMEHINT, LBL_SCHEMEHINT);
    SetDlgItemLabel(hDlg, IDC_SCHEDULEGROUP, LBL_SCHEDULEGROUP);
    SetDlgItemLabel(hDlg, IDC_SCHEDULEHINT, LBL_SCHEDULEHINT);
    SetDlgItemLabel(hDlg, IDC_STARTHEADER, LBL_STARTHEADER);
    SetDlgItemLabel(hDlg, IDC_ENDHEADER, LBL_ENDHEADER);
    SetDlgItemLabel(hDlg, IDOK, LBL_OK);
    SetDlgItemLabel(hDlg, IDCANCEL, LBL_CANCEL);

    LoadSettings(&settings);

    InitSchemeList(hDlg, IDC_SCHEMENAME, settings.szScheme);

    for (m = 0; m < 12; m++)
    {
        SetDlgItemLabel(hDlg, IDC_MONTH_BASE + m, LBL_MONTH + m);
        InitHourField(hDlg, IDC_START_BASE + m, settings.startHr[m]);
        InitHourField(hDlg, IDC_END_BASE + m, settings.endHr[m]);
    }

    CenterOnScreen(hDlg);
}

/*---------------------------------------------------------------------------
 *  Function:   OnVScroll
 *
 *  Purpose:    Steps an hour field up or down on an arrow click, wrapping
 *              at midnight. An invalid or empty field becomes 0.
 *
 *  Parameters:
 *      hDlg    [in]  Settings dialog.
 *      wParam  [in]  SB_LINEUP or SB_LINEDOWN; others are ignored.
 *      lParam  [in]  High word holds the arrow control's handle.
 *
 *  Side Effects:
 *      Moves the focus to the hour field.
 *---------------------------------------------------------------------------*/
void OnVScroll(HWND hDlg, WPARAM wParam, LPARAM lParam)
{
    int nId;
    int hour;

    if (wParam != SB_LINEUP && wParam != SB_LINEDOWN)
        return;

    nId = GetDlgCtrlID((HWND)HIWORD(lParam)) - IDC_SPIN_OFFSET;
    if (!GetHour(hDlg, nId, &hour))
        hour = 0;
    else if (wParam == SB_LINEUP)
        hour = (hour + 1) % 24;
    else
        hour = (hour + 23) % 24;

    SetDlgItemInt(hDlg, nId, hour, FALSE);
    FocusField(hDlg, nId);
}

/*---------------------------------------------------------------------------
 *  Function:   OnCommand
 *
 *  Purpose:    Handles the OK and Cancel buttons.
 *
 *  Parameters:
 *      hDlg    [in]  Settings dialog.
 *      wParam  [in]  Control ID.
 *
 *  Returns:
 *      TRUE for IDOK and IDCANCEL, otherwise FALSE.
 *
 *  Side Effects:
 *      May end the dialog; OK does so only after a successful save.
 *---------------------------------------------------------------------------*/
BOOL OnCommand(HWND hDlg, WPARAM wParam)
{
    switch (wParam)
    {
    case IDOK:
        if (OnOk(hDlg))
            EndDialog(hDlg, IDOK);
        return TRUE;

    case IDCANCEL:
        EndDialog(hDlg, IDCANCEL);
        return TRUE;
    }
    return FALSE;
}
