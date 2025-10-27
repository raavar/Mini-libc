// SPDX-License-Identifier: BSD-3-Clause

#include <sys/mman.h>
#include <errno.h>
#include <internal/syscall.h>

void *mmap(void *addr, size_t length, int prot, int flags, int fd, off_t offset)
{
	/* TODO: Implement mmap(). */

	// Cast everything to long to match syscall() wrapper signature and call syscall() wrapper
	long result = syscall(__NR_mmap, (long)addr, (long)length, (long)prot, (long)flags, (long)fd, (long)offset);

	// Check if there was an error
	if (result < 0) {
		// Set errno variable
		errno = -result;

		// Return MAP_FAILED to indicate error
		return MAP_FAILED;
	}

	// Cast to void* and return the address of the mapped area
	return (void *)result;
}

void *mremap(void *old_address, size_t old_size, size_t new_size, int flags)
{
	/* TODO: Implement mremap(). */

	// Cast everything to long to match syscall() wrapper signature and call syscall() wrapper
	long result = syscall(__NR_mremap, (long)old_address, (long)old_size, (long)new_size, (long)flags);

	// Check if there was an error
	if (result < 0) {
		// Set errno variable
		errno = -result;

		// Return MAP_FAILED to indicate error
		return MAP_FAILED;
	}
	
	// Cast to void* and return the address of the remapped area
	return (void *)result;
}

int munmap(void *addr, size_t length)
{
	/* TODO: Implement munmap(). */

	// Cast everything to long to match syscall() wrapper signature and call syscall() wrapper
	long result = syscall(__NR_munmap, (long)addr, (long)length);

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
