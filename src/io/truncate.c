// SPDX-License-Identifier: BSD-3-Clause

#include <unistd.h>
#include <internal/syscall.h>
#include <errno.h>

int truncate(const char *path, off_t length)
{
	/* TODO: Implement truncate(). */

	// Cast everything to long to match syscall() wrapper signature and call syscall() wrapper
	long result = syscall(__NR_truncate, (long)path, (long)length);

	// Check if there was an error
	if (result < 0) {
		// set errno variable
		errno = -result;

		// return -1 to indicate error
		return -1;
	}

	// Return 0 to indicate success
	return 0;
}
