#pragma once

#include "Mcd_include.h"
#include "stc/Mcd_CommandQueue.h"

#include "rsc/resource.h"

Mcd_CommandQueue Mcd_ui_queue;
HWND Mcd_ui_window;

INT_PTR CALLBACK Mcd_ui_main(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);