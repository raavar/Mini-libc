// SPDX-License-Identifier: BSD-3-Clause

#include <time.h>
#include <internal/syscall.h>
#include <errno.h>

int nanosleep(const struct timespec *requested, struct timespec *remaining) {
    // Cast everything to long to match syscall() wrapper signature and call syscall() wrapper
    long result = syscall(__NR_nanosleep, (long)requested, (long)remaining);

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
