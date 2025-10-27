// SPDX-License-Identifier: BSD-3-Clause

#include <unistd.h>
#include <internal/syscall.h>
#include <errno.h>

off_t lseek(int fd, off_t offset, int whence)
{
	/* TODO: Implement lseek(). */

	// Cast everything to long to match syscall() wrapper signature and call syscall() wrapper
	long result = syscall(__NR_lseek, (long)fd, (long)offset, (long)whence);

	// Check if there was an error
	if (result < 0) {
		// Set errno variable
		errno = -result;

		// return -1 to indicate error
		return -1;
	}

	// Cast to off_t to match lseek() signature and return the resulting offset
	return (off_t)result;
}
