#include "Mcd_commands.h"

int Mcd_command_post(Mcd_CommandQueue* dst, Mcd_CommandType type, void* data, size_t data_len)
{
	// The UI thread doesn't use its own message queue, it looks for windows messages.
	if (dst == &Mcd_ui_queue)
	{
		if (!PostMessageW(Mcd_ui_window, type, (WPARAM)data_len, (LPARAM)data))
			// don't log error because this code can be called by logging function
			Mcd_free(data);
		return 0;
	}

	Mcd_Command* cmd = Mcd_malloc(sizeof(Mcd_Command));
	cmd->type = type;

	return 0;
}