/*****************************************************************************
 *  FILE:        PALETTE.CPP
 *  PROJECT:     Night Mode - Color Scheduler for Windows 3.1x
 *  CREATED:     2026-12-05
 *
 *  DESCRIPTION:
 *      Applies the night color scheme and restores the day colors. The day
 *      colors and current mode are persisted, so a restart at night doesn't
 *      back up night colors as day colors.
 *
 *  DEPENDENCIES:
 *      CONTROL.INI [color schemes]: 21 comma-separated colors in a fixed
 *      order, each a hex BGR value (decimal "R G B" is also accepted).
 *      Writes WIN.INI [colors], the current scheme in CONTROL.INI and state
 *      sections of NIGHTMOD.INI. SetSysColors alone lasts only the session.
 *****************************************************************************/

#include "src\nightmod.h"
#include <stdlib.h>
#include <string.h>

#define MAX_SYS_COLORS  21

typedef struct tagSysColorMap {
    int nIndex;
    const char *lpszIniKey;
} SYSCOLORMAP;

/* Windows 3.1 CONTROL.INI [color schemes] 21-element order */
static SYSCOLORMAP g_ColorMap[MAX_SYS_COLORS] = {
    { COLOR_BACKGROUND,          "Background" },
    { COLOR_APPWORKSPACE,        "AppWorkspace" },
    { COLOR_WINDOW,              "Window" },
    { COLOR_WINDOWTEXT,          "WindowText" },
    { COLOR_MENU,                "Menu" },
    { COLOR_MENUTEXT,            "MenuText" },
    { COLOR_ACTIVECAPTION,       "ActiveTitle" },
    { COLOR_INACTIVECAPTION,     "InactiveTitle" },
    { COLOR_CAPTIONTEXT,         "TitleText" },
    { COLOR_ACTIVEBORDER,        "ActiveBorder" },
    { COLOR_INACTIVEBORDER,      "InactiveBorder" },
    { COLOR_WINDOWFRAME,         "WindowFrame" },
    { COLOR_SCROLLBAR,           "Scrollbar" },
    { COLOR_BTNFACE,             "ButtonFace" },
    { COLOR_BTNSHADOW,           "ButtonShadow" },
    { COLOR_BTNTEXT,             "ButtonText" },
    { COLOR_GRAYTEXT,            "GrayText" },
    { COLOR_HIGHLIGHT,           "Hilight" },
    { COLOR_HIGHLIGHTTEXT,       "HilightText" },
    { COLOR_INACTIVECAPTIONTEXT, "InactiveTitleText" },
    { COLOR_BTNHIGHLIGHT,        "ButtonHilight" }
};

/*---------------------------------------------------------------------------
 *  Function:   ParseRgbString
 *
 *  Purpose:    Parses a decimal "R G B" color; commas are accepted too.
 *
 *  Parameters:
 *      lpszRgb     [in]  String to parse.
 *      crFallback  [in]  Result if there are fewer than three values.
 *
 *  Returns:
 *      The color, with each component clamped to 0..255.
 *---------------------------------------------------------------------------*/
static COLORREF ParseRgbString(const char *lpszRgb, COLORREF crFallback)
{
    int r = 0, g = 0, b = 0;
    const char *p = lpszRgb;

    if (!p || !*p)
        return crFallback;

    p += strspn(p, " \t");
    if (!*p) return crFallback;
    r = atoi(p);

    p += strcspn(p, " \t,");
    p += strspn(p, " \t,");
    if (!*p) return crFallback;
    g = atoi(p);

    p += strcspn(p, " \t,");
    p += strspn(p, " \t,");
    if (!*p) return crFallback;
    b = atoi(p);

    if (r < 0) r = 0; else if (r > 255) r = 255;
    if (g < 0) g = 0; else if (g > 255) g = 255;
    if (b < 0) b = 0; else if (b > 255) b = 255;

    return RGB((BYTE)r, (BYTE)g, (BYTE)b);
}

/*---------------------------------------------------------------------------
 *  Function:   ParseSchemeToken
 *
 *  Purpose:    Parses one color of a scheme: a hex BGR value, or decimal
 *              "R G B" if it contains spaces.
 *
 *  Parameters:
 *      lpszToken   [in]  Token to parse.
 *      crFallback  [in]  Result if the token is NULL or blank.
 *
 *  Returns:
 *      The parsed color.
 *---------------------------------------------------------------------------*/
static COLORREF ParseSchemeToken(const char *lpszToken, COLORREF crFallback)
{
    const char *p = lpszToken;

    if (!p)
        return crFallback;

    p += strspn(p, " \t");
    if (!*p)
        return crFallback;

    if (strpbrk(p, " \t") != NULL)
        return ParseRgbString(p, crFallback);

    return (COLORREF)(strtoul(p, NULL, 16) & 0x00FFFFFFUL);
}

/*---------------------------------------------------------------------------
 *  Function:   FormatColorRefRgb
 *
 *  Purpose:    Formats a color as decimal "R G B".
 *
 *  Parameters:
 *      cr       [in]  Color.
 *      lpszOut  [out] Receives the text; needs at least 12 characters.
 *---------------------------------------------------------------------------*/
static void FormatColorRefRgb(COLORREF cr, char *lpszOut)
{
    wsprintf(lpszOut, "%u %u %u",
             (UINT)GetRValue(cr),
             (UINT)GetGValue(cr),
             (UINT)GetBValue(cr));
}

/*---------------------------------------------------------------------------
 *  Function:   IsAlreadyNightInIni
 *
 *  Purpose:    Checks the persisted mode; g_szNightIni must be set.
 *
 *  Returns:
 *      TRUE if the night colors are in effect, otherwise FALSE.
 *---------------------------------------------------------------------------*/
static BOOL IsAlreadyNightInIni(void)
{
    char szMode[16];
    GetPrivateProfileString("State", "Mode", "Day",
                            szMode, sizeof(szMode), g_szNightIni);
    return (lstrcmpi(szMode, "Night") == 0);
}

/*---------------------------------------------------------------------------
 *  Function:   BackupDayState
 *
 *  Purpose:    Saves the day scheme name and colors. Does nothing at night,
 *              so night colors are never saved as day colors.
 *
 *  Side Effects:
 *      Writes NIGHTMOD.INI.
 *---------------------------------------------------------------------------*/
static void BackupDayState(void)
{
    char szCurScheme[80];
    int i;

    EnsureNightIniExists();

    if (IsAlreadyNightInIni())
        return;

    GetPrivateProfileString("current", "color schemes", "",
                            szCurScheme, sizeof(szCurScheme), "CONTROL.INI");
    WritePrivateProfileString("DayScheme", "Name", szCurScheme, g_szNightIni);

    for (i = 0; i < MAX_SYS_COLORS; i++)
    {
        char szFallback[24];
        char szVal[32];

        FormatColorRefRgb(GetSysColor(g_ColorMap[i].nIndex), szFallback);
        GetProfileString("colors", g_ColorMap[i].lpszIniKey,
                         szFallback, szVal, sizeof(szVal));
        WritePrivateProfileString("DayColorsBackup", g_ColorMap[i].lpszIniKey,
                                  szVal, g_szNightIni);
    }
}

/*---------------------------------------------------------------------------
 *  Function:   LoadSchemeColorsFromControlIni
 *
 *  Purpose:    Reads a color scheme in the form SetSysColors() takes.
 *
 *  Parameters:
 *      lpszSchemeName  [in]  Scheme name.
 *      ids             [out] Receives the system color indexes.
 *      vals            [out] Receives the colors.
 *      lpCount         [out] Receives the number of colors read.
 *
 *  Returns:
 *      TRUE if at least one color was read, otherwise FALSE.
 *---------------------------------------------------------------------------*/
static BOOL LoadSchemeColorsFromControlIni(const char *lpszSchemeName,
                                          int ids[MAX_SYS_COLORS],
                                          COLORREF vals[MAX_SYS_COLORS],
                                          int *lpCount)
{
    char szSchemeLine[512];
    char szToken[32];
    const char *p;
    int idx = 0;

    *lpCount = 0;
    if (!lpszSchemeName || !lpszSchemeName[0])
        return FALSE;

    GetPrivateProfileString("color schemes", lpszSchemeName, "",
                            szSchemeLine, sizeof(szSchemeLine), "CONTROL.INI");
    if (!szSchemeLine[0])
        return FALSE;

    p = szSchemeLine;
    while (*p && idx < MAX_SYS_COLORS)
    {
        int t = 0;

        p += strspn(p, " \t");
        while (*p && *p != ',' && t < (int)sizeof(szToken) - 1)
        {
            szToken[t++] = *p++;
        }
        szToken[t] = '\0';

        while (t > 0 && (szToken[t - 1] == ' ' || szToken[t - 1] == '\t'))
            szToken[--t] = '\0';

        if (szToken[0] != '\0')
        {
            ids[idx] = g_ColorMap[idx].nIndex;
            vals[idx] = ParseSchemeToken(szToken, GetSysColor(g_ColorMap[idx].nIndex));
            idx++;
        }

        if (*p == ',') p++;
    }

    *lpCount = idx;
    return (idx > 0);
}

/*---------------------------------------------------------------------------
 *  Function:   BroadcastColorUpdate
 *
 *  Purpose:    Tells all applications that the colors have changed.
 *
 *  Side Effects:
 *      Sends WM_WININICHANGE, posts WM_SYSCOLORCHANGE and repaints the
 *      whole screen.
 *---------------------------------------------------------------------------*/
static void BroadcastColorUpdate(void)
{
    /* Sent, not posted: the string has to outlive the delivery, and /unregister exits at once. */
    SendMessage(HWND_BROADCAST, WM_WININICHANGE, 0, (LPARAM)"colors");
    PostMessage(HWND_BROADCAST, WM_SYSCOLORCHANGE, 0, 0L);
    InvalidateRect(NULL, NULL, TRUE);
}

/*---------------------------------------------------------------------------
 *  Function:   ApplyPalette
 *
 *  Purpose:    Applies the night scheme or restores the day colors.
 *
 *  Parameters:
 *      bNight  [in]  TRUE for night, FALSE for day.
 *
 *  Side Effects:
 *      Changes the system colors and writes WIN.INI, CONTROL.INI and
 *      NIGHTMOD.INI. Restoring does nothing unless night colors are in effect.
 *---------------------------------------------------------------------------*/
void ApplyPalette(BOOL bNight)
{
    int ids[MAX_SYS_COLORS];
    COLORREF vals[MAX_SYS_COLORS];
    int count = 0;
    int i;

    EnsureNightIniExists();

    if (bNight)
    {
        char szNightScheme[80];

        BackupDayState();
        GetPrivateProfileString("NightScheme", "Name", "",
                                szNightScheme, sizeof(szNightScheme),
                                g_szNightIni);

        if (LoadSchemeColorsFromControlIni(szNightScheme, ids, vals, &count))
        {
            WritePrivateProfileString("current", "color schemes",
                                      szNightScheme, "CONTROL.INI");

            for (i = 0; i < count; i++)
            {
                char szRgb[24];
                FormatColorRefRgb(vals[i], szRgb);
                WriteProfileString("colors", g_ColorMap[i].lpszIniKey, szRgb);
            }

            SetSysColors(count, ids, vals);
            WritePrivateProfileString("State", "Mode", "Night", g_szNightIni);
            BroadcastColorUpdate();
        }
    }
    else
    {
        char szDayScheme[80];

        /* Restoring the backup is only needed to undo night colors; otherwise it would overwrite day edits. */
        if (!IsAlreadyNightInIni())
            return;

        GetPrivateProfileString("DayScheme", "Name", "",
                                szDayScheme, sizeof(szDayScheme),
                                g_szNightIni);

        for (i = 0; i < MAX_SYS_COLORS; i++)
        {
            char szFallback[24];
            char szSavedRgb[32];

            FormatColorRefRgb(GetSysColor(g_ColorMap[i].nIndex), szFallback);
            GetPrivateProfileString("DayColorsBackup",
                                    g_ColorMap[i].lpszIniKey,
                                    szFallback,
                                    szSavedRgb,
                                    sizeof(szSavedRgb),
                                    g_szNightIni);

            WriteProfileString("colors", g_ColorMap[i].lpszIniKey, szSavedRgb);
            ids[i] = g_ColorMap[i].nIndex;
            vals[i] = ParseRgbString(szSavedRgb, GetSysColor(g_ColorMap[i].nIndex));
        }

        WritePrivateProfileString("current", "color schemes",
                                  szDayScheme, "CONTROL.INI");

        SetSysColors(MAX_SYS_COLORS, ids, vals);
        WritePrivateProfileString("State", "Mode", "Day", g_szNightIni);
        BroadcastColorUpdate();
    }
}

/*---------------------------------------------------------------------------
 *  Function:   RestoreDayColors
 *
 *  Purpose:    Restores the day colors if night colors are in effect. Needs
 *              no window, and doesn't create NIGHTMOD.INI if there's none.
 *
 *  Side Effects:
 *      Sets g_szNightIni; see ApplyPalette().
 *---------------------------------------------------------------------------*/
void RestoreDayColors(void)
{
    NlGetIniPath(g_szNightIni, sizeof(g_szNightIni));
    if (IsAlreadyNightInIni())
        ApplyPalette(FALSE);
}

/*---------------------------------------------------------------------------
 *  Function:   ValidateNightScheme
 *
 *  Purpose:    Checks that the configured night scheme exists. LoadConfig()
 *              must have run.
 *
 *  Parameters:
 *      hWnd  [in]  Owner of the error message.
 *
 *  Returns:
 *      TRUE if the scheme exists, otherwise FALSE.
 *
 *  Side Effects:
 *      Shows an error message on failure.
 *---------------------------------------------------------------------------*/
BOOL ValidateNightScheme(HWND hWnd)
{
    char szNightScheme[80];
    char szSchemeLine[512];

    GetPrivateProfileString("NightScheme", "Name", "",
                            szNightScheme, sizeof(szNightScheme), g_szNightIni);

    if (!szNightScheme[0])
    {
        MessageBox(hWnd, g_szUndefinedMsg, g_szWindowTitle,
                   MB_OK | MB_ICONEXCLAMATION);
        return FALSE;
    }

    GetPrivateProfileString("color schemes", szNightScheme, "",
                            szSchemeLine, sizeof(szSchemeLine), "CONTROL.INI");

    if (!szSchemeLine[0])
    {
        MessageBox(hWnd, g_szUndefinedMsg, g_szWindowTitle,
                   MB_OK | MB_ICONEXCLAMATION);
        return FALSE;
    }

    return TRUE;
}
