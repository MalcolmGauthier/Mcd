#include "Mcd_ui_main.h"

extern UINT MCD_WIN_MESSAGE_SHOW;

INT_PTR CALLBACK Mcd_UI_main(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
        case WM_INITDIALOG:
            return TRUE;

        case WM_COMMAND:
            switch (LOWORD(wParam))
            {
            case ID_BTN_PLAY:
                return TRUE;
            case ID_BTN_PAUSE:
                return TRUE;
            }
            break;

        case WM_CLOSE:
            EndDialog(hwnd, 0);
            return TRUE;
    }

    if (msg == MCD_WIN_MESSAGE_SHOW)
    {
        ShowWindow(hwnd, SW_RESTORE);
        SetForegroundWindow(hwnd);
    }

    return FALSE;
}