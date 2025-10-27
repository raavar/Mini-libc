// SPDX-License-Identifier: BSD-3-Clause

#include <fcntl.h>
#include <internal/syscall.h>
#include <stdarg.h>
#include <errno.h>

int open(const char *filename, int flags, ...)
{
	/* TODO: Implement open system call. */

	// Initialize mode variable
	mode_t mode = 0;

	// Get mode variable if O_CREAT flag is present
	if (flags & O_CREAT) {
		// Declare an arguments list
		va_list args;

		// Read all arguments after flags argument
		va_start(args, flags);

		// Get the mode argument from the arguments list
		mode = va_arg(args, mode_t);

		// Clean up the arguments list
		va_end(args);
	}

	// Cast everything to long to match syscall() wrapper signature and call syscall() wrapper
	long result = syscall(__NR_open, (long)filename, (long)flags, (long)mode);

	// Check if there was an error
	if (result < 0) {
		// Set errno variable
		errno = -result;

		// Return -1 to indicate error
		return -1;
	}

	// Cast to int to match open() signature and return the file descriptor
	return (int)result;
}
