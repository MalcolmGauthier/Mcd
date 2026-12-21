#include "Mcd_log.h"

// this nonesense is required to convert a macro's expansion into a string.
#define MCD_MACRO_STR_PRE(x) #x
#define MCD_MACRO_STR(macro) MCD_MACRO_STR_PRE(macro)

static struct Mcd_LogEntry Mcd_log_entries[MCD_LOG_MAX_ENTRIES];
static uint32_t Mcd_log_head = 0;
static bool Mcd_log_limit_reached = false;
static SRWLOCK Mcd_log_lock = SRWLOCK_INIT;
static Mcd_CommandQueue* Mcd_log_target = NULL;

void Mcd_log_error(Mcd_ErrorSeverity severity, const char* message)
{
	const char too_long_msg[] = "[LOG TOO LONG]";
	bool msg_lim_warning = false;

	AcquireSRWLockExclusive(&Mcd_log_lock);

	Mcd_log_entries[Mcd_log_head].severity = severity;
	GetSystemTime(&Mcd_log_entries[Mcd_log_head].timestamp);

	// strcpy_s not available due to no CRT
	char* dst = Mcd_log_entries[Mcd_log_head].message;
	// StringCchCopyA truncates and null-terminates dst upon buffer limit being reached.
	if (FAILED(StringCchCopyA(dst, MCD_LOG_MAX_MESSAGE_LEN, message)) && MCD_LOG_MAX_MESSAGE_LEN > sizeof(too_long_msg))
	{
		StringCchCopyA(dst + MCD_LOG_MAX_MESSAGE_LEN - sizeof(too_long_msg), sizeof(too_long_msg), too_long_msg);
	}

	if (Mcd_log_target)
	{
		Mcd_LogEntry* data = Mcd_malloc(sizeof(Mcd_LogEntry));
		*data = Mcd_log_entries[Mcd_log_head];
		Mcd_command_post(Mcd_log_target, MCD_CMD_0U_LOG_ENTRY, data, sizeof(Mcd_LogEntry));
	}

	Mcd_log_head++;
	if (Mcd_log_head >= MCD_LOG_MAX_ENTRIES)
	{
		Mcd_log_head = 0;
		if (!Mcd_log_limit_reached)
		{
			msg_lim_warning = true;
			Mcd_log_limit_reached = true;
		}
	}

	ReleaseSRWLockExclusive(&Mcd_log_lock);

	if (msg_lim_warning)
		Mcd_log_error(MCD_ERRORSEV_WARNING, "Log limit reached. Only the last "MCD_MACRO_STR(MCD_LOG_MAX_ENTRIES)" entries will be stored.");
}

void Mcd_log(const char* message)
{
	Mcd_log_error(MCD_ERRORSEV_INFO, message);
}

#define MCD_LOG_MAX_LINE_LEN (MCD_LOG_MAX_MESSAGE_LEN + 36) // excludes the null terminator
static const char* Mcd_log_severity_tag(Mcd_ErrorSeverity severity)
{
	switch (severity)
	{
		case MCD_ERRORSEV_WARNING: 
			return "[WARNING]";

		case MCD_ERRORSEV_ERROR:   
			return "[ERROR]";

		case MCD_ERRORSEV_CRITICAL:
			return "[CRITICAL]";

		default:                   
		case MCD_ERRORSEV_INFO:
			return "[INFO]";
	}
}
size_t Mcd_log_format_entry(const Mcd_LogEntry* e, char* out)
{
	const SYSTEMTIME* t = &e->timestamp;
	size_t len = 0;

	wsprintfA(out, "%04d-%02d-%02d|%02d:%02d:%02d.%03d ",
		t->wYear, t->wMonth, t->wDay, t->wHour, t->wMinute, t->wSecond, t->wMilliseconds);

	StringCchCatA(out, MCD_LOG_MAX_LINE_LEN + 1, Mcd_log_severity_tag(e->severity));
	StringCchCatA(out, MCD_LOG_MAX_LINE_LEN + 1, " ");
	StringCchCatA(out, MCD_LOG_MAX_LINE_LEN + 1, e->message);
	StringCchCatA(out, MCD_LOG_MAX_LINE_LEN + 1, "\r\n");

	(void)StringCchLengthA(out, MCD_LOG_MAX_LINE_LEN + 1, &len);
	return len;
}

size_t Mcd_log_subscribe(Mcd_CommandQueue* target, Mcd_LogEntry** out_entries)
{
	Mcd_LogEntry* snap = (Mcd_LogEntry*)Mcd_malloc(sizeof(Mcd_LogEntry) * MCD_LOG_MAX_ENTRIES);
	if (!snap)
		return 0;

	AcquireSRWLockExclusive(&Mcd_log_lock);

	uint32_t count = Mcd_log_limit_reached ? MCD_LOG_MAX_ENTRIES : Mcd_log_head;
	uint32_t index = Mcd_log_limit_reached ? Mcd_log_head : 0;

	for (uint32_t n = 0; n < count; n++)
	{
		snap[n] = Mcd_log_entries[index];
		index++;
		if (index >= MCD_LOG_MAX_ENTRIES)
			index = 0;
	}

	ReleaseSRWLockExclusive(&Mcd_log_lock);

	Mcd_log_target = target;

	*out_entries = snap;
	return count;
}

void Mcd_log_unsubscribe(void)
{
	AcquireSRWLockExclusive(&Mcd_log_lock);
	Mcd_log_target = NULL;
	ReleaseSRWLockExclusive(&Mcd_log_lock);
}