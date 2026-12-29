/*****************************************************************************
 *  FILE:        CONFIG.CPP
 *  PROJECT:     Night Mode - Color Scheduler for Windows 3.1x
 *  CREATED:     2026-12-23
 *
 *  DESCRIPTION:
 *      NIGHTMOD.INI access, label and schedule defaults (Budapest), and the
 *      built-in night schemes. Missing entries are filled in without replacing
 *      existing ones; schemes are installed only while the INI file is absent.
 *
 *  DEPENDENCIES:
 *      NIGHTMOD.INI in the Windows directory and CONTROL.INI [color schemes].
 *      The label table must stay in the order of the LBL_ enum in NIGHTLIB.H.
 *****************************************************************************/

#define NIGHTLIB_BUILD
#include "src\nightlib.h"
#include <stdlib.h>
#include <string.h>

#define DEF_NIGHT_SCHEME           "CS Night Mode"
#define DEF_NIGHT_SCHEME_VALUE     "1E1E1E,1E1E1E,252525,F0F0F0,2C2C2C,F0F0F0,6A4A24,3A3A3A,FFFFFF,4A4A4A,333333,404040,1A1A1A,2C2C2C,111111,F0F0F0,8E8E93,FF840A,FFFFFF,C8C8C8,4A4A4A"
#define DEF_NIGHT_SCHEME_256       "CS Night Mode (256 colors)"
/* the 20 colors Windows reserves in 256-color mode, so they're never dithered. */
#define DEF_NIGHT_SCHEME_256_VALUE "000000,A4A0A0,A4A0A0,000000,A4A0A0,000000,800000,828282,FFFFFF,C0C0C0,C0C0C0,000000,C0C0C0,C0C0C0,000000,000000,C0C0C0,800000,FFFFFF,C0C0C0,FFFFFF"

typedef struct tagLabel {
    const char *lpszKey;
    const char *lpszDefault;
} LABEL;

/*
 * [i18n] keys and English defaults, in LBL_ order.
 * The month keys also name the [Schedule] entries, which are never translated.
 */
static const LABEL g_Labels[LBL_COUNT] = {
    { "WindowTitle",             "Color Scheduler" },
    { "NightStartLabel",         "Night start:" },
    { "NightEndLabel",           "Night end:" },
    { "UndefinedNightSchemeMsg", "The current night scheme is undefined. Check available schemes in Control Panel, and select one. Relaunch afterwards." },
    { "AppletDescription",       "Adjust options for the night mode color scheduler." },
    { "NightSchemeGroup",        "Night Scheme" },
    { "ScheduleGroup",           "Schedule" },
    { "StartHeader",             "Start" },
    { "EndHeader",               "End" },
    { "OkButton",                "OK" },
    { "CancelButton",            "Cancel" },
    { "NoSchemeMsg",             "Choose a night scheme." },
    { "InvalidHourMsg",          "Enter an hour from 0 to 23." },
    { "SameHoursMsg",            "The night start and end hours cannot be the same." },
    { "SaveFailedMsg",           "The settings could not be saved to nightmod.ini." },
    { "SchemeHint",              "Use the Color settings to edit the scheme." },
    { "ScheduleHint",            "Set the night start and end for each month in a 24 hr format." },
    { "January",                 "January" },
    { "February",                "February" },
    { "March",                   "March" },
    { "April",                   "April" },
    { "May",                     "May" },
    { "June",                    "June" },
    { "July",                    "July" },
    { "August",                  "August" },
    { "September",               "September" },
    { "October",                 "October" },
    { "November",                "November" },
    { "December",                "December" },
    { "QuitConfirmMsg",          "Do you want to quit the scheduler? Your colors will no longer change between day and night." }
};

/* Default Budapest (47.5 N, 19.0 E) monthly schedule, indexed 0..11 */
static const int g_DefStartHr[12] = { 17, 17, 18, 20, 21, 21, 21, 20, 19, 18, 17, 16 };
static const int g_DefEndHr[12]   = {  7,  7,  6,  6,  5,  5,  5,  6,  6,  7,  7,  7 };

static char g_szNightIni[NL_PATH_SIZE] = "";

/*---------------------------------------------------------------------------
 *  Function:   InitNightIniPath
 *
 *  Purpose:    Builds the path of NIGHTMOD.INI on first use. Falls back to
 *              the bare file name if the Windows directory can't be had.
 *
 *  Side Effects:
 *      Caches the path in g_szNightIni.
 *---------------------------------------------------------------------------*/
static void InitNightIniPath(void)
{
    char szWinDir[128];
    int len;

    if (g_szNightIni[0] != '\0')
        return;

    len = GetWindowsDirectory(szWinDir, sizeof(szWinDir));
    if (len <= 0 || len >= (int)sizeof(szWinDir) - 14)
    {
        lstrcpyn(g_szNightIni, "NIGHTMOD.INI", sizeof(g_szNightIni));
        return;
    }

    if (szWinDir[len - 1] == '\\')
        wsprintf(g_szNightIni, "%sNIGHTMOD.INI", szWinDir);
    else
        wsprintf(g_szNightIni, "%s\\NIGHTMOD.INI", szWinDir);
}

/*---------------------------------------------------------------------------
 *  Function:   FileExistsWin16
 *
 *  Purpose:    Checks whether a file exists.
 *
 *  Parameters:
 *      lpszPath  [in]  Path of the file.
 *
 *  Returns:
 *      TRUE if the file exists, otherwise FALSE.
 *---------------------------------------------------------------------------*/
static BOOL FileExistsWin16(const char *lpszPath)
{
    OFSTRUCT ofs;
    HFILE hFile = OpenFile(lpszPath, &ofs, OF_EXIST);
    return (hFile != HFILE_ERROR);
}

/*---------------------------------------------------------------------------
 *  Function:   NlGetIniPath
 *
 *  Purpose:    Gets the path of NIGHTMOD.INI.
 *
 *  Parameters:
 *      lpszBuf  [out] Receives the path, truncated to fit.
 *      cbBuf    [in]  Buffer size; NL_PATH_SIZE holds any path.
 *---------------------------------------------------------------------------*/
void NLAPI NlGetIniPath(LPSTR lpszBuf, int cbBuf)
{
    InitNightIniPath();
    lstrcpyn(lpszBuf, g_szNightIni, cbBuf);
}

/*---------------------------------------------------------------------------
 *  Function:   KeyExists
 *
 *  Purpose:    Checks for a key in NIGHTMOD.INI, even one with no value.
 *
 *  Parameters:
 *      lpszSection  [in]  Section name.
 *      lpszKey      [in]  Key name, not case sensitive.
 *
 *  Returns:
 *      TRUE if the key exists, otherwise FALSE.
 *---------------------------------------------------------------------------*/
static BOOL KeyExists(const char *lpszSection, const char *lpszKey)
{
    char szKeys[128];
    const char *p;

    /* Without a key name, gives the double-NUL terminated list of the section's keys. */
    GetPrivateProfileString(lpszSection, NULL, "", szKeys, sizeof(szKeys), g_szNightIni);

    for (p = szKeys; *p; p += lstrlen(p) + 1)
        if (lstrcmpi(p, lpszKey) == 0)
            return TRUE;

    return FALSE;
}

/*---------------------------------------------------------------------------
 *  Function:   AddKeyIfMissing
 *
 *  Purpose:    Gives a missing or empty NIGHTMOD.INI entry its default.
 *
 *  Parameters:
 *      lpszSection  [in]  Section name.
 *      lpszKey      [in]  Key name.
 *      lpszDefault  [in]  Value to write.
 *
 *  Side Effects:
 *      May write NIGHTMOD.INI.
 *---------------------------------------------------------------------------*/
static void AddKeyIfMissing(const char *lpszSection, const char *lpszKey,
                            const char *lpszDefault)
{
    char szValue[2];

    GetPrivateProfileString(lpszSection, lpszKey, "", szValue, sizeof(szValue), g_szNightIni);
    if (!szValue[0])
        WritePrivateProfileString(lpszSection, lpszKey, lpszDefault, g_szNightIni);
}

/*---------------------------------------------------------------------------
 *  Function:   NlEnsureIniComplete
 *
 *  Purpose:    Gives every missing or empty entry of NIGHTMOD.INI its
 *              default, except an empty night scheme name.
 *
 *  Side Effects:
 *      Writes NIGHTMOD.INI, creating it if needed. If the file was missing
 *      (first run), also adds the night schemes to CONTROL.INI.
 *---------------------------------------------------------------------------*/
void NLAPI NlEnsureIniComplete(void)
{
    int i;

    InitNightIniPath();

    /* Only on first run, so that schemes removed or edited later stay that way. */
    if (!FileExistsWin16(g_szNightIni))
    {
        WritePrivateProfileString("color schemes", DEF_NIGHT_SCHEME, DEF_NIGHT_SCHEME_VALUE, "CONTROL.INI");
        WritePrivateProfileString("color schemes", DEF_NIGHT_SCHEME_256, DEF_NIGHT_SCHEME_256_VALUE, "CONTROL.INI");
    }

    /* An empty night scheme name is kept, for the application to report. */
    if (!KeyExists("NightScheme", "Name"))
        WritePrivateProfileString("NightScheme", "Name", DEF_NIGHT_SCHEME, g_szNightIni);

    for (i = 0; i < 12; i++)
    {
        char szSched[16];

        wsprintf(szSched, "%d,%d", g_DefStartHr[i], g_DefEndHr[i]);
        AddKeyIfMissing("Schedule", g_Labels[LBL_MONTH + i].lpszKey, szSched);
    }

    for (i = 0; i < LBL_COUNT; i++)
        AddKeyIfMissing("i18n", g_Labels[i].lpszKey, g_Labels[i].lpszDefault);

    AddKeyIfMissing("DayScheme", "Name", "");
    AddKeyIfMissing("State", "Mode", "Day");
}

/*---------------------------------------------------------------------------
 *  Function:   NlLoadLabel
 *
 *  Purpose:    Loads a translated label, or its English default if missing
 *              or empty.
 *
 *  Parameters:
 *      nLabel   [in]  LBL_ index (must be < LBL_COUNT; not checked).
 *      lpszBuf  [out] Receives the label.
 *      cbBuf    [in]  Buffer size.
 *---------------------------------------------------------------------------*/
void NLAPI NlLoadLabel(int nLabel, LPSTR lpszBuf, int cbBuf)
{
    InitNightIniPath();

    GetPrivateProfileString("i18n", g_Labels[nLabel].lpszKey, g_Labels[nLabel].lpszDefault,
                            lpszBuf, cbBuf, g_szNightIni);
    if (!lpszBuf[0])
        lstrcpyn(lpszBuf, g_Labels[nLabel].lpszDefault, cbBuf);
}

/*---------------------------------------------------------------------------
 *  Function:   NlLoadNightScheme
 *
 *  Purpose:    Loads the night scheme name, or the default scheme if there
 *              is no entry.
 *
 *  Parameters:
 *      lpszBuf  [out] Receives the name.
 *      cbBuf    [in]  Buffer size.
 *---------------------------------------------------------------------------*/
void NLAPI NlLoadNightScheme(LPSTR lpszBuf, int cbBuf)
{
    InitNightIniPath();

    GetPrivateProfileString("NightScheme", "Name", DEF_NIGHT_SCHEME,
                            lpszBuf, cbBuf, g_szNightIni);
}

/*---------------------------------------------------------------------------
 *  Function:   NlLoadMonthSchedule
 *
 *  Purpose:    Loads one month's night hours. Missing hours get the built-in
 *              defaults; out of range hours are clamped to 0..23.
 *
 *  Parameters:
 *      monthIdx   [in]  Month (0..11; not checked).
 *      lpStartHr  [out] Receives the night start hour.
 *      lpEndHr    [out] Receives the night end hour.
 *---------------------------------------------------------------------------*/
void NLAPI NlLoadMonthSchedule(int monthIdx, int FAR *lpStartHr, int FAR *lpEndHr)
{
    char szDefault[16];
    char szBuf[32];
    const char *p;
    int sHr = g_DefStartHr[monthIdx];
    int eHr = g_DefEndHr[monthIdx];

    InitNightIniPath();

    wsprintf(szDefault, "%d,%d", sHr, eHr);
    GetPrivateProfileString("Schedule", g_Labels[LBL_MONTH + monthIdx].lpszKey,
                            szDefault, szBuf, sizeof(szBuf), g_szNightIni);

    p = szBuf;
    p += strspn(p, " \t");
    if (*p)
    {
        sHr = atoi(p);
        p += strcspn(p, ", \t;");
        p += strspn(p, ", \t;");
        if (*p)
            eHr = atoi(p);
    }

    if (sHr < 0) sHr = 0; else if (sHr > 23) sHr = 23;
    if (eHr < 0) eHr = 0; else if (eHr > 23) eHr = 23;

    *lpStartHr = sHr;
    *lpEndHr   = eHr;
}

/*---------------------------------------------------------------------------
 *  Function:   NlSaveMonthSchedule
 *
 *  Purpose:    Saves one month's night hours.
 *
 *  Parameters:
 *      monthIdx  [in]  Month (0..11; not checked).
 *      startHr   [in]  Night start hour; not checked.
 *      endHr     [in]  Night end hour; not checked.
 *
 *  Returns:
 *      Nonzero on success, zero on failure.
 *
 *  Side Effects:
 *      Writes NIGHTMOD.INI.
 *---------------------------------------------------------------------------*/
BOOL NLAPI NlSaveMonthSchedule(int monthIdx, int startHr, int endHr)
{
    char szSched[16];

    InitNightIniPath();

    wsprintf(szSched, "%d,%d", startHr, endHr);
    return WritePrivateProfileString("Schedule", g_Labels[LBL_MONTH + monthIdx].lpszKey,
                                     szSched, g_szNightIni);
}
