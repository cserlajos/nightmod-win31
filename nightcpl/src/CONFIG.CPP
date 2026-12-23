#include "src\nightcpl.h"
#include <stdlib.h>
#include <string.h>

/* The defaults below match the ones used by the Night Mode application. */
#define DEF_NIGHT_SCHEME           "CS Night Mode"
#define DEF_NIGHT_SCHEME_VALUE     "1E1E1E,1E1E1E,252525,F0F0F0,2C2C2C,F0F0F0,6A4A24,3A3A3A,FFFFFF,4A4A4A,333333,404040,1A1A1A,2C2C2C,111111,F0F0F0,8E8E93,FF840A,FFFFFF,C8C8C8,4A4A4A"
#define DEF_NIGHT_SCHEME_256       "CS Night Mode (256 colors)"
/* the 20 colors Windows reserves in 256-color mode, so they're never dithered. */
#define DEF_NIGHT_SCHEME_256_VALUE "000000,A4A0A0,A4A0A0,000000,A4A0A0,000000,800000,828282,FFFFFF,C0C0C0,C0C0C0,000000,C0C0C0,C0C0C0,000000,000000,C0C0C0,800000,FFFFFF,C0C0C0,FFFFFF"
#define DEF_START_LABEL            "Night start:"
#define DEF_END_LABEL              "Night end:"
#define DEF_UNDEF_MSG              "The current night scheme is undefined. Check available schemes in Control Panel, and update the setting in nightmod.ini. Relaunch afterwards."
#define SCHEME_LIST_FIRST_SIZE     1024
#define SCHEME_LIST_MAX_SIZE       32767

typedef struct tagLabel {
    const char *lpszKey;
    const char *lpszDefault;
} LABEL;

/*
 * [i18n] keys and English defaults, in LBL_ order. WindowTitle is shared with the application.
 * The month keys also name the [Schedule] entries, which are never translated.
 */
static const LABEL g_Labels[LBL_COUNT] = {
    { "WindowTitle",       "Color Scheduler" },
    { "AppletDescription", "Adjust options for the night mode color scheduler." },
    { "NightSchemeGroup",  "Night Scheme" },
    { "ScheduleGroup",     "Schedule" },
    { "StartHeader",       "Start" },
    { "EndHeader",         "End" },
    { "OkButton",          "OK" },
    { "CancelButton",      "Cancel" },
    { "NoSchemeMsg",       "Choose a night scheme." },
    { "InvalidHourMsg",    "Enter an hour from 0 to 23." },
    { "SameHoursMsg",      "The night start and end hours cannot be the same." },
    { "SaveFailedMsg",     "The settings could not be saved to nightmod.ini." },
    { "SchemeHint",        "Use the Color settings to edit the scheme." },
    { "ScheduleHint",      "Set the night start and end for each month in a 24 hr format." },
    { "January",           "January" },
    { "February",          "February" },
    { "March",             "March" },
    { "April",             "April" },
    { "May",               "May" },
    { "June",              "June" },
    { "July",              "July" },
    { "August",            "August" },
    { "September",         "September" },
    { "October",           "October" },
    { "November",          "November" },
    { "December",          "December" }
};

/* Default Budapest (47.5 N, 19.0 E) monthly schedule, indexed 0..11 */
static const int g_DefStartHr[12] = { 17, 17, 18, 20, 21, 21, 21, 20, 19, 18, 17, 16 };
static const int g_DefEndHr[12]   = {  7,  7,  6,  6,  5,  5,  5,  6,  6,  7,  7,  7 };

static char g_szNightIni[144] = "";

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

static BOOL FileExistsWin16(const char *lpszPath)
{
    OFSTRUCT ofs;
    HFILE hFile = OpenFile(lpszPath, &ofs, OF_EXIST);
    return (hFile != HFILE_ERROR);
}

/*
 * The application does its first-run setup only while NIGHTMOD.INI is missing,
 * so do all of it here before the applet creates the file.
 */
static void EnsureNightIniExists(void)
{
    int i;

    InitNightIniPath();

    if (FileExistsWin16(g_szNightIni))
        return;

    WritePrivateProfileString("NightScheme", "Name", DEF_NIGHT_SCHEME, g_szNightIni);
    WritePrivateProfileString("color schemes", DEF_NIGHT_SCHEME, DEF_NIGHT_SCHEME_VALUE, "CONTROL.INI");
    WritePrivateProfileString("color schemes", DEF_NIGHT_SCHEME_256, DEF_NIGHT_SCHEME_256_VALUE, "CONTROL.INI");

    for (i = 0; i < 12; i++)
    {
        char szSched[16];

        wsprintf(szSched, "%d,%d", g_DefStartHr[i], g_DefEndHr[i]);
        WritePrivateProfileString("Schedule", g_Labels[LBL_MONTH + i].lpszKey, szSched, g_szNightIni);
    }

    /* AddMissingLabels takes care of the applet's own labels. */
    WritePrivateProfileString("i18n", "NightStartLabel", DEF_START_LABEL, g_szNightIni);
    WritePrivateProfileString("i18n", "NightEndLabel", DEF_END_LABEL, g_szNightIni);
    WritePrivateProfileString("i18n", "UndefinedNightSchemeMsg", DEF_UNDEF_MSG, g_szNightIni);

    WritePrivateProfileString("DayScheme", "Name", "", g_szNightIni);
    WritePrivateProfileString("State", "Mode", "Day", g_szNightIni);
}

/* Writes the English text for every label of the applet without a value, ready to be translated. */
void AddMissingLabels(void)
{
    char szValue[2];
    int i;

    EnsureNightIniExists();

    for (i = 0; i < LBL_COUNT; i++)
    {
        GetPrivateProfileString("i18n", g_Labels[i].lpszKey, "",
                                szValue, sizeof(szValue), g_szNightIni);
        if (!szValue[0])
            WritePrivateProfileString("i18n", g_Labels[i].lpszKey, g_Labels[i].lpszDefault,
                                      g_szNightIni);
    }
}

void LoadLabel(int nLabel, char *lpszBuf, int cbBuf)
{
    InitNightIniPath();

    GetPrivateProfileString("i18n", g_Labels[nLabel].lpszKey, g_Labels[nLabel].lpszDefault,
                            lpszBuf, cbBuf, g_szNightIni);
    if (!lpszBuf[0])
        lstrcpyn(lpszBuf, g_Labels[nLabel].lpszDefault, cbBuf);
}

/* Returns a double-NUL terminated list of scheme names, to be freed with GlobalFree, or NULL. */
HGLOBAL LoadSchemeNames(void)
{
    long cbNames = SCHEME_LIST_FIRST_SIZE;

    for (;;)
    {
        HGLOBAL hNames = GlobalAlloc(GHND, cbNames);
        int len;

        if (!hNames)
            return NULL;

        len = GetPrivateProfileString("color schemes", NULL, "", (LPSTR)GlobalLock(hNames),
                                      (int)cbNames, "CONTROL.INI");
        GlobalUnlock(hNames);

        if (len < cbNames - 2 || cbNames == SCHEME_LIST_MAX_SIZE)
            return hNames;

        GlobalFree(hNames);
        cbNames *= 2;
        if (cbNames > SCHEME_LIST_MAX_SIZE)
            cbNames = SCHEME_LIST_MAX_SIZE;
    }
}

static void ReadMonthSchedule(int monthIdx, int *lpStartHr, int *lpEndHr)
{
    char szDefault[16];
    char szBuf[32];
    const char *p;
    int sHr = g_DefStartHr[monthIdx];
    int eHr = g_DefEndHr[monthIdx];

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

void LoadSettings(SETTINGS *lpSettings)
{
    int m;

    InitNightIniPath();

    GetPrivateProfileString("NightScheme", "Name", DEF_NIGHT_SCHEME,
                            lpSettings->szScheme, sizeof(lpSettings->szScheme),
                            g_szNightIni);

    for (m = 0; m < 12; m++)
        ReadMonthSchedule(m, &lpSettings->startHr[m], &lpSettings->endHr[m]);
}

BOOL SaveSettings(const SETTINGS *lpSettings)
{
    int m;

    EnsureNightIniExists();

    if (!WritePrivateProfileString("NightScheme", "Name", lpSettings->szScheme, g_szNightIni))
        return FALSE;

    for (m = 0; m < 12; m++)
    {
        char szSched[16];

        wsprintf(szSched, "%d,%d", lpSettings->startHr[m], lpSettings->endHr[m]);
        if (!WritePrivateProfileString("Schedule", g_Labels[LBL_MONTH + m].lpszKey,
                                       szSched, g_szNightIni))
            return FALSE;
    }

    return TRUE;
}

void NotifyScheduler(void)
{
    HWND hWnd = FindWindow(SCHEDULER_CLASS, NULL);
    UINT msg = RegisterWindowMessage(CONFIG_CHANGED_MSG);

    if (hWnd && msg)
        PostMessage(hWnd, msg, 0, 0L);
}
