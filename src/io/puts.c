// SPDX-License-Identifier: BSD-3-Clause

#include <stdio.h>
#include <string.h>
#include <internal/io.h>

int puts(const char *str) {
    // Use write() wrapper to write the string to stdout (file descriptor 1)
    ssize_t bytes_written_number = write(STDOUT, str, strlen(str));

    // Check if write was successful
    if (bytes_written_number < 0) {
        // Return EOF to indicate error
        return EOF;
    }

    // Write a newline character
    ssize_t newline_written = write(STDOUT, "\n", strlen("\n"));

    // Check if write was successful
    if (newline_written < 0) {
        return EOF;
    }

    // Return the number of written bytes + 1 for the newline
    return (int)(bytes_written_number + 1);
}
