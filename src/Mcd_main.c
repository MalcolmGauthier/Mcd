#include "Mcd_include.h"

#include "Mcd_ui.h"
#include "Mcd_logic.h"
#include "Mcd_io.h"
#include "rsc/resource.h"

UINT MCD_WIN_MESSAGE_SHOW = 0;

static int Mcd_main(HINSTANCE instance)
{
    INT_PTR result;

    MCD_WIN_MESSAGE_SHOW = RegisterWindowMessageW(L"McdPlayerShow");

    HANDLE mutex = CreateMutexW(NULL, FALSE, L"Local\\McdPlayer_Instance");
    if (GetLastError() == ERROR_ALREADY_EXISTS)
    {
        if (mutex)
            CloseHandle(mutex);

        PostMessageW(HWND_BROADCAST, MCD_WIN_MESSAGE_SHOW, 0, 0);
        return -1;
    }

    HANDLE logic_thread = CreateThread(NULL, 0, Mcd_logic_main, NULL, 0, NULL);
    HANDLE io_thread = CreateThread(NULL, 0, Mcd_io_main, NULL, 0, NULL);
    result = DialogBoxParamW(instance, MAKEINTRESOURCE(ID_DIALOG), NULL, Mcd_ui_main, 0L);

    return (int)result;
}

// One of my main goals is for this application to be lightweight. However, after testing, and empty win32 dialog program produced
// an exe of 104kb. As it turns out, 100 of those 104 kb contain the C RunTime. Therefore, I can reduce the size of my application by
// 100kb by having the linker not link the CRT. The drawback to this is that I don't have the CRT, and thus have to manually start/exit
// the application (as seen below) and do not have access to any of the C standard library's functions. (Macro-only headers are fine though.)
// 
// However, to maintain access to debug tools, I do want to link the CRT in debug mode. Thus, both of the two possible "main" functions set
// themselves to both call the same main function after having done anything they needed to do (which is only something for the CRT-less main).
#ifdef NDEBUG
void WINAPI WinMainCRTStartup(void)
{
    HINSTANCE instance = GetModuleHandleW(NULL);

    INT_PTR result = Mcd_main(instance);

    ExitProcess((UINT)result);
}
#else
int WINAPI WinMain(_In_ HINSTANCE hInst, _In_opt_ HINSTANCE hPrev, _In_ LPSTR args, _In_ int show)
{
    return Mcd_main(hInst);
}
#endif