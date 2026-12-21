#pragma once

#include "Mcd_include.h"
#include "Mcd_commands.h"

#define MCD_LOG_MAX_MESSAGE_LEN 512
#define MCD_LOG_MAX_ENTRIES 1024

typedef enum Mcd_ErrorSeverity
{
	// Not an error, just for info being logged.
	MCD_ERRORSEV_INFO,

	// Something went wrong and was properly handled or something happened that should be noted.
	MCD_ERRORSEV_WARNING,

	// Something went wrong and caused intended behavior to not happen. 
	// This will cause an error dialog window to open up to notify the user.
	MCD_ERRORSEV_ERROR,

	// Only for errors so bad the application is forced to shut down. 
	// This will cause an error dialog window to open up to notify the user and close the application.
	MCD_ERRORSEV_CRITICAL
}
Mcd_ErrorSeverity;

typedef struct Mcd_LogEntry
{
	Mcd_ErrorSeverity severity;
	SYSTEMTIME timestamp;
	char message[MCD_LOG_MAX_MESSAGE_LEN];
}
Mcd_LogEntry;

// Logs message into info log with indicated severity level.
// This also opens an error dialog or closes the application if the reported error is severe enough.
void Mcd_log_error(Mcd_ErrorSeverity severity, const char* message);

// Logs message into info log. [INFO] severity level automatically applied.
void Mcd_log(const char* message);

// Converts an Mcd_LogEntry structure into a string of text with its timestamp and severity level.
// Line of text gets written to "out", and function returns length of the outputed string.
// Note that "out" MUST be a buffer that is at least MCD_LOG_MAX_MESSAGE_LEN + 36 characters long. Otherwise, an overrun is possible.
size_t Mcd_log_format_entry(const Mcd_LogEntry* e, char* out);

// Outputs a copy of all current log entries to the array pointed to by "out_entries", then sets up the queue specified at "target" to receive
// a command/message whenever a new log entry is added.
// Crucial to note that "out_entries" is a reference to an array of log entries that is at least MCD_LOG_MAX_ENTRIES in length.
// Returns the number of entries outputted to "out_entries".
size_t Mcd_log_subscribe(Mcd_CommandQueue* target, Mcd_LogEntry** out_entries);

// Unsubscribes the currently-subscribed command queue from any future new log entry messages.
void Mcd_log_unsubscribe(void);