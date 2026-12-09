#include <stdio.h>
#include <Windows.h>
#include "rsc/resource.h"

INT_PTR CALLBACK DlgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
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
    return FALSE;
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR args, int show)
{
    return (int)DialogBox(hInst, MAKEINTRESOURCE(ID_DIALOG), NULL, DlgProc);
}