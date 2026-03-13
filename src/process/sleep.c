// SPDX-License-Identifier: BSD-3-Clause

#include <unistd.h>
#include <time.h>

unsigned int sleep(unsigned int seconds) {
    // Declare structs for nanosleep() call
    struct timespec requested, remaining;

    // Set the requested sleep time
    requested.tv_sec = seconds;
    requested.tv_nsec = 0;

    // Call nanosleep and handle interruption if necessary
    if (nanosleep(&requested, &remaining) == -1) {
        // Return the remaining seconds if interrupted
        return (unsigned int)remaining.tv_sec;
    }

    // Return 0 to indicate successful sleep
    return 0;
}
