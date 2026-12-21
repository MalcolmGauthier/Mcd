#pragma once

#include "Mcd_include.h"
#include "stc/Mcd_CommandQueue.h"
#include "Mcd_ui.h"

int Mcd_command_post(Mcd_CommandQueue* dst, Mcd_CommandType type, void* data, size_t data_len);