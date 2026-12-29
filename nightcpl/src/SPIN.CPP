/*****************************************************************************
 *  FILE:        SPIN.CPP
 *  PROJECT:     Night Mode - Color Scheduler for Windows 3.1x
 *  CREATED:     2026-12-23
 *
 *  DESCRIPTION:
 *      Custom control with stacked up/down arrows, in the style of the Control
 *      Panel applets, as Windows 3.1 has no standard one. Clicks, repeated
 *      while held, reach the parent as WM_VSCROLL (SB_LINEUP / SB_LINEDOWN).
 *
 *  DEPENDENCIES:
 *      GDI drawing in system colors, mouse capture and a USER timer.
 *****************************************************************************/

#include "src\nightcpl.h"

#define ID_REPEAT       1
#define DELAY_MS        400     /* hold time before repeating */
#define REPEAT_MS       100

/* Only one window can capture the mouse, so one set of variables is enough. */
static HWND g_hWndPressed = NULL;
static UINT g_nPressed;                 /* SB_LINEUP or SB_LINEDOWN */
static BOOL g_bOverPressed;             /* the cursor is still on the pressed arrow */

/* Both halves get the same height, so that the two triangles come out the same size. */
static void GetArrowRect(HWND hWnd, UINT nArrow, RECT *lpRect)
{
    int height;

    GetClientRect(hWnd, lpRect);
    height = lpRect->bottom;
    if (nArrow == SB_LINEUP)
        lpRect->bottom = (height + 1) / 2;  /* an odd height shares the middle line */
    else
        lpRect->top = height / 2;
}

static void DrawArrow(HDC hdc, HWND hWnd, UINT nArrow)
{
    BOOL bPressed = (g_hWndPressed == hWnd && g_nPressed == nArrow && g_bOverPressed);
    HBRUSH hbrFace = CreateSolidBrush(GetSysColor(bPressed ? COLOR_BTNSHADOW : COLOR_BTNFACE));
    HBRUSH hbrFrame = CreateSolidBrush(GetSysColor(COLOR_WINDOWFRAME));
    HBRUSH hbrArrow = CreateSolidBrush(GetSysColor(COLOR_BTNTEXT));
    RECT rc;
    RECT rcRow;
    int rows;
    int x;
    int y;
    int i;

    GetArrowRect(hWnd, nArrow, &rc);
    FillRect(hdc, &rc, hbrFace);
    FrameRect(hdc, &rc, hbrFrame);

    /* A stepped triangle like the Control Panel's: rows 1, 3, 3, 5, 5, 7 pixels wide. */
    rows = rc.bottom - rc.top - 4;

    x = (rc.left + rc.right) / 2;
    y = rc.top + (rc.bottom - rc.top - rows) / 2;
    for (i = 0; i < rows; i++)
    {
        int rowY = (nArrow == SB_LINEUP) ? y + i : y + rows - 1 - i;
        int half = (i + 1) / 2;         /* i counts from the tip */

        SetRect(&rcRow, x - half, rowY, x + half + 1, rowY + 1);
        FillRect(hdc, &rcRow, hbrArrow);
    }

    DeleteObject(hbrFace);
    DeleteObject(hbrFrame);
    DeleteObject(hbrArrow);
}

static void NotifyParent(HWND hWnd)
{
    SendMessage(GetParent(hWnd), WM_VSCROLL, g_nPressed, MAKELPARAM(0, hWnd));
}

static void ReleaseArrow(HWND hWnd)
{
    if (g_hWndPressed != hWnd)
        return;

    g_hWndPressed = NULL;
    KillTimer(hWnd, ID_REPEAT);
    if (GetCapture() == hWnd)
        ReleaseCapture();
    InvalidateRect(hWnd, NULL, FALSE);
}

LRESULT CALLBACK _export SpinWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    PAINTSTRUCT ps;
    HDC hdc;
    RECT rc;
    POINT pt;
    BOOL bOver;
    int cy;

    switch (msg)
    {
    case WM_CREATE:
        /*
         * Replace the template's width to keep the 2:3 proportions of the Control Panel
         * arrows with any dialog font. An odd width gives the triangles a middle column.
         */
        cy = ((LPCREATESTRUCT)lParam)->cy;
        SetWindowPos(hWnd, NULL, 0, 0, (cy * 2 / 3) | 1, cy,
                     SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
        return 0;

    case WM_PAINT:
        hdc = BeginPaint(hWnd, &ps);
        DrawArrow(hdc, hWnd, SB_LINEUP);
        DrawArrow(hdc, hWnd, SB_LINEDOWN);
        EndPaint(hWnd, &ps);
        return 0;

    case WM_LBUTTONDOWN:
        GetClientRect(hWnd, &rc);
        g_hWndPressed = hWnd;
        g_nPressed = ((int)HIWORD(lParam) < rc.bottom / 2) ? SB_LINEUP : SB_LINEDOWN;
        g_bOverPressed = TRUE;
        SetCapture(hWnd);
        InvalidateRect(hWnd, NULL, FALSE);
        UpdateWindow(hWnd);
        SetTimer(hWnd, ID_REPEAT, DELAY_MS, NULL);
        NotifyParent(hWnd);
        return 0;

    case WM_MOUSEMOVE:
        if (g_hWndPressed == hWnd)
        {
            pt.x = (int)LOWORD(lParam);
            pt.y = (int)HIWORD(lParam);
            GetArrowRect(hWnd, g_nPressed, &rc);
            bOver = PtInRect(&rc, pt);
            if (bOver != g_bOverPressed)
            {
                g_bOverPressed = bOver;
                InvalidateRect(hWnd, NULL, FALSE);
            }
        }
        return 0;

    case WM_TIMER:
        if (GetCapture() != hWnd)
        {
            ReleaseArrow(hWnd);
        }
        else
        {
            SetTimer(hWnd, ID_REPEAT, REPEAT_MS, NULL);  /* replaces the initial delay */
            if (g_bOverPressed)
                NotifyParent(hWnd);
        }
        return 0;

    case WM_LBUTTONUP:
    case WM_DESTROY:
        ReleaseArrow(hWnd);
        return 0;
    }
    return DefWindowProc(hWnd, msg, wParam, lParam);
}

BOOL RegisterSpinClass(HINSTANCE hInstance)
{
    WNDCLASS wc;

    wc.style         = CS_GLOBALCLASS;
    wc.lpfnWndProc   = SpinWndProc;
    wc.cbClsExtra    = 0;
    wc.cbWndExtra    = 0;
    wc.hInstance     = hInstance;
    wc.hIcon         = NULL;
    wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = NULL;
    wc.lpszMenuName  = NULL;
    wc.lpszClassName = SPIN_CLASS;

    return RegisterClass(&wc);
}
