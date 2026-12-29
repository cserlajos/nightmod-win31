/*****************************************************************************
 *  FILE:        RESOURCE.H
 *  PROJECT:     Night Mode - Color Scheduler for Windows 3.1x
 *  CREATED:     2026-12-23
 *
 *  DESCRIPTION:
 *      Resource and control IDs of the applet. The month grid and its arrows
 *      are addressed by arithmetic on base IDs.
 *
 *  DEPENDENCIES:
 *      Shared by the C++ sources and NIGHTCPL.RC: keep it to plain #defines.
 *****************************************************************************/

#define IDI_MAIN            101
#define IDD_SETTINGS        201

#define IDC_SCHEMEGROUP     1001
#define IDC_SCHEMENAME      1002
#define IDC_SCHEDULEGROUP   1003
#define IDC_STARTHEADER     1004
#define IDC_ENDHEADER       1005
#define IDC_SCHEMEHINT      1006
#define IDC_SCHEDULEHINT    1007

/* Month grid: add the month index 0..11 to each base. */
#define IDC_MONTH_BASE      1100
#define IDC_START_BASE      1200
#define IDC_END_BASE        1400
/* The up/down arrows of an hour field have the field's ID plus this. */
#define IDC_SPIN_OFFSET     100
