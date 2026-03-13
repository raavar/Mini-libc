// SPDX-License-Identifier: BSD-3-Clause

#include <sys/stat.h>
#include <internal/syscall.h>
#include <fcntl.h>
#include <errno.h>

int stat(const char *restrict path, struct stat *restrict buf)
{
	/* TODO: Implement stat(). */

	// Cast everything to long to match syscall() wrapper signature and call syscall() wrapper
	long result = syscall(__NR_stat, (long)path, (long)buf);

	// Check if there was an error
	if (result < 0) {
		// Set errno variable
		errno = -result;

		// Return -1 to indicate error
		return -1;
	}

	// Return 0 to indicate success
	return 0;
}
