#include "src\nightmod.h"
#include <stdlib.h>
#include <string.h>

#define DEF_WINDOW_TITLE           "Color Scheduler"
#define DEF_NIGHT_SCHEME           "CS Night Mode"
#define DEF_NIGHT_SCHEME_VALUE     "1E1E1E,1E1E1E,252525,F0F0F0,2C2C2C,F0F0F0,6A4A24,3A3A3A,FFFFFF,4A4A4A,333333,404040,1A1A1A,2C2C2C,111111,F0F0F0,8E8E93,FF840A,FFFFFF,C8C8C8,4A4A4A"
#define DEF_NIGHT_SCHEME_256       "CS Night Mode (256 colors)"
/* the 20 colors Windows reserves in 256-color mode, so they're never dithered. */
#define DEF_NIGHT_SCHEME_256_VALUE "000000,A4A0A0,A4A0A0,000000,A4A0A0,000000,800000,828282,FFFFFF,C0C0C0,C0C0C0,000000,C0C0C0,C0C0C0,000000,000000,C0C0C0,800000,FFFFFF,C0C0C0,FFFFFF"
#define DEF_START_LABEL            "Night start:"
#define DEF_END_LABEL              "Night end:"
#define DEF_UNDEF_MSG              "The current night scheme is undefined. Check available schemes in Control Panel, and update the setting in nightmod.ini. Relaunch afterwards."

typedef struct tagMonthSchedule {
    int startHr;
    int endHr;
} MONTHSCHEDULE;

static const char *g_szMonthNames[12] = {
    "January", "February", "March", "April", "May", "June",
    "July", "August", "September", "October", "November", "December"
};

/* Default Budapest (47.5 N, 19.0 E) monthly schedule, indexed 0..11 */
static MONTHSCHEDULE g_Schedule[12] = {
    { 17, 7 },  /* January */
    { 17, 7 },  /* February */
    { 18, 6 },  /* March */
    { 20, 6 },  /* April */
    { 21, 5 },  /* May */
    { 21, 5 },  /* June */
    { 21, 5 },  /* July */
    { 20, 6 },  /* August */
    { 19, 6 },  /* September */
    { 18, 7 },  /* October */
    { 17, 7 },  /* November */
    { 16, 7 }   /* December */
};

char g_szWindowTitle[64]   = DEF_WINDOW_TITLE;
char g_szStartPrefix[64]   = DEF_START_LABEL;
char g_szEndPrefix[64]     = DEF_END_LABEL;
char g_szUndefinedMsg[256] = DEF_UNDEF_MSG;
char g_szNightIni[144]     = "";

static MONTHSCHEDULE g_CachedSchedule[12];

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

void EnsureNightIniExists(void)
{
    int m;

    InitNightIniPath();

    if (!FileExistsWin16(g_szNightIni))
    {
        WritePrivateProfileString("NightScheme", "Name", DEF_NIGHT_SCHEME, g_szNightIni);
        WritePrivateProfileString("color schemes", DEF_NIGHT_SCHEME, DEF_NIGHT_SCHEME_VALUE, "CONTROL.INI");
        WritePrivateProfileString("color schemes", DEF_NIGHT_SCHEME_256, DEF_NIGHT_SCHEME_256_VALUE, "CONTROL.INI");

        for (m = 0; m < 12; m++)
        {
            char szSched[16];
            wsprintf(szSched, "%d,%d", g_Schedule[m].startHr, g_Schedule[m].endHr);
            WritePrivateProfileString("Schedule", g_szMonthNames[m], szSched, g_szNightIni);
        }

        WritePrivateProfileString("i18n", "WindowTitle", DEF_WINDOW_TITLE, g_szNightIni);
        WritePrivateProfileString("i18n", "NightStartLabel", DEF_START_LABEL, g_szNightIni);
        WritePrivateProfileString("i18n", "NightEndLabel", DEF_END_LABEL, g_szNightIni);
        WritePrivateProfileString("i18n", "UndefinedNightSchemeMsg", DEF_UNDEF_MSG, g_szNightIni);

        WritePrivateProfileString("DayScheme", "Name", "", g_szNightIni);
        WritePrivateProfileString("State", "Mode", "Day", g_szNightIni);
    }
}

void LoadI18nLabels(HWND hWnd)
{
    char szCurTitle[64];

    GetPrivateProfileString("i18n", "WindowTitle", DEF_WINDOW_TITLE,
                            g_szWindowTitle, sizeof(g_szWindowTitle), g_szNightIni);
    if (!g_szWindowTitle[0])
        lstrcpyn(g_szWindowTitle, DEF_WINDOW_TITLE, sizeof(g_szWindowTitle));

    GetPrivateProfileString("i18n", "NightStartLabel", DEF_START_LABEL,
                            g_szStartPrefix, sizeof(g_szStartPrefix), g_szNightIni);
    if (!g_szStartPrefix[0])
        lstrcpyn(g_szStartPrefix, DEF_START_LABEL, sizeof(g_szStartPrefix));

    GetPrivateProfileString("i18n", "NightEndLabel", DEF_END_LABEL,
                            g_szEndPrefix, sizeof(g_szEndPrefix), g_szNightIni);
    if (!g_szEndPrefix[0])
        lstrcpyn(g_szEndPrefix, DEF_END_LABEL, sizeof(g_szEndPrefix));

    GetPrivateProfileString("i18n", "UndefinedNightSchemeMsg", DEF_UNDEF_MSG,
                            g_szUndefinedMsg, sizeof(g_szUndefinedMsg), g_szNightIni);
    if (!g_szUndefinedMsg[0])
        lstrcpyn(g_szUndefinedMsg, DEF_UNDEF_MSG, sizeof(g_szUndefinedMsg));

    if (hWnd)
    {
        GetWindowText(hWnd, szCurTitle, sizeof(szCurTitle));
        if (lstrcmp(szCurTitle, g_szWindowTitle) != 0)
            SetWindowText(hWnd, g_szWindowTitle);
    }
}

static void ReadMonthScheduleFromIni(int monthIdx, int *lpStartHr, int *lpEndHr)
{
    char szDefault[16];
    char szBuf[32];
    const char *p;
    int sHr = g_Schedule[monthIdx].startHr;
    int eHr = g_Schedule[monthIdx].endHr;

    wsprintf(szDefault, "%d,%d", sHr, eHr);
    GetPrivateProfileString("Schedule", g_szMonthNames[monthIdx],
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

void LoadConfig(HWND hWnd)
{
    int m;

    EnsureNightIniExists();
    LoadI18nLabels(hWnd);

    for (m = 0; m < 12; m++)
        ReadMonthScheduleFromIni(m, &g_CachedSchedule[m].startHr, &g_CachedSchedule[m].endHr);
}

void GetMonthSchedule(int monthIdx, int *lpStartHr, int *lpEndHr)
{
    *lpStartHr = g_CachedSchedule[monthIdx].startHr;
    *lpEndHr   = g_CachedSchedule[monthIdx].endHr;
}
