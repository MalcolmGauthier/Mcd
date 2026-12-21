#pragma once

#include "Mcd_include.h"
#include "Mcd_Command.h"

#define MCD_COMMAND_QUEUE_MAX_COMMANDS 256
#define MCD_COMMAND_QUEUE_MAX_PRIORITY_COMMANDS 64

typedef enum Mcd_QueueLock
{
	MCD_QUEUE_UNLOCKED,
	MCD_QUEUE_LOCKED
}
Mcd_Queue_Lock;

typedef struct Mcd_CommandQueue
{
	Mcd_Command commands[MCD_COMMAND_QUEUE_MAX_COMMANDS];
	Mcd_Command priority_commands[MCD_COMMAND_QUEUE_MAX_PRIORITY_COMMANDS];

	uint16_t head;
	uint16_t tail;

	uint16_t priority_head;
	uint16_t priority_tail;

	Mcd_Queue_Lock lock_status;
	bool use_winapi_messages;
}
Mcd_CommandQueue;