// SPDX-License-Identifier: BSD-3-Clause

#include <string.h>

char *strcpy(char *destination, const char *source)
{
	/* TODO: Implement strcpy(). */

	// Declare a position index that exists after the for
	size_t position = 0;

	// Iterating source char vector
	for (; source[position] != '\0'; position++) {
		// Copy each character to corespondent position
		destination[position] = source[position];
	}

	// Put null at the end of destination
	destination[position] = '\0';

	// Return destination pointer
	return destination;
}

char *strncpy(char *destination, const char *source, size_t len)
{
	/* TODO: Implement strncpy(). */

	// Declare a position index that exists after the for
	size_t position = 0;

	// Iterating source char vector
	for(; source[position] != '\0' && position < len; position++) {
		// Copy each character to corespondent position
		destination[position] = source[position];
	}

	// Padding with null
	for (; position < len; position++) {
		destination[position] = '\0';
	}

	// Return destination pointer
	return destination;
}

char *strcat(char *destination, const char *source)
{
	/* TODO: Implement strcat(). */

	// Declare a position index
	size_t index = 0;

	// Move the index to the end of destination
	while (destination[index] != '\0') {
		index++;
	}

	// Copy each character of source to destination
	for (size_t source_index = 0; source[source_index] != '\0'; source_index++, index++) {
		destination[index] = source[source_index];
	}

	// Put null at the end of destination
	destination[index] = '\0';

	// Return destination pointer
	return destination;
}

char *strncat(char *destination, const char *source, size_t len)
{
	/* TODO: Implement strncat(). */

	// Declare a position index
	size_t index = 0;

	// Move the index to the end of destination
	while (destination[index] != '\0') {
		index++;
	}

	// Copy no more than len characters from source to destination
	for (size_t source_index = 0; source[source_index] != '\0' && source_index < len; source_index++, index++) {
		destination[index] = source[source_index];
	}

	// Put null at the end of destination
	destination[index] = '\0';

	// Return destination pointer
	return destination;
}

int strcmp(const char *str1, const char *str2)
{
	/* TODO: Implement strcmp(). */

	// Declare a position index
	size_t index = 0;

	// Iterate each character of str1 and str2
	for (; str1[index] != '\0' && str2[index] != '\0'; index++) {
		// Check the characters at current index
		if (str1[index] < str2[index]) {
			return -1;
		} else if (str1[index] > str2[index]) {
			return 1;
		}
	}

	// Case str1 ended first and str2 still have at least one character
	if (str1[index] == '\0' && str2[index] != '\0') {
		return -1;
	}

	// Case str2 ended first and str1 still have at least one character
	if (str1[index] != '\0' && str2[index] == '\0') {
		return 1;
	}

	// Case if both ended and are equal
	return 0;
}

int strncmp(const char *str1, const char *str2, size_t len)
{
	/* TODO: Implement strncmp(). */

	// Declare a position index
	size_t index = 0;

	// Iterate each character of str1 and str2, but no more than len characters
	for (; str1[index] != '\0' && str2[index] != '\0' && index < len; index++) {
		// Check the characters at current index
		if (str1[index] < str2[index]) {
			return -1;
		} else if (str1[index] > str2[index]) {
			return 1;
		}
	}

	// Case str1 ended first and str2 still have at least one character and we haven't reached len characters
	if (str1[index] == '\0' && str2[index] != '\0' && index < len) {
		return -1;
	}

	// Case str2 ended first and str1 still have at least one character and we haven't reached len characters
	if (str1[index] != '\0' && str2[index] == '\0' && index < len) {
		return 1;
	}

	// Case if we reached len characters and both are equal until this point
	// or both are equal and have less or equal to len characters
	return 0;
}

size_t strlen(const char *str)
{
	size_t i = 0;

	for (; *str != '\0'; str++, i++)
		;

	return i;
}

char *strchr(const char *str, int c)
{
	/* TODO: Implement strchr(). */

	// Iterate each character of str
	for (size_t index = 0; str[index] != '\0'; index++) {
		// Check if we found the character c
		if (str[index] == (char)c) {
			// Return the address of the first found character
			return (char *)(str + index);
		}
	}

	// Case if we didn't find the character c
	return NULL;
}

char *strrchr(const char *str, int c)
{
	/* TODO: Implement strrchr(). */

	// Declare a pointer to store the address of the last found character
	char *last_found = NULL;

	// Iterate each character of str
	for (size_t index = 0; str[index] != '\0'; index++) {
		// Check if we found the character c
		if (str[index] == (char)c) {
			// Store the current address of the found character
			last_found = (char *)(str + index);
		}
	}

	// Return the address of the last found character or NULL if not found
	return last_found;
}

char *strstr(const char *haystack, const char *needle)
{
	/* TODO: Implement strstr(). */

	// Iterate each character of haystack
	for (size_t haystack_index = 0; haystack[haystack_index] != '\0'; haystack_index++) {
		// Declare a variable if we found the needle
		int needle_found = 1;

		// Iterate each character of needle
		for (size_t needle_index = 0; needle[needle_index] != '\0'; needle_index++) {
			// Check if the corespondent character in haystack exists
			if (haystack[haystack_index + needle_index] != '\0') {
				// Check if the characters aren't equal
				if (haystack[haystack_index + needle_index] != needle[needle_index]) {
					// Bad luck, we didn't find the needle
					needle_found = 0;
					break;
				}
			} else {
				// Haystack doesn't have enough characters to match needle anymore
				needle_found = 0;
				break;
			}
		}

		// If we found the needle, return the address of the first occurrence
		if (needle_found) {
			return (char *)(haystack + haystack_index);
		}
	}

	// Return NULL in case we didn't find the needle
	return NULL;
}

char *strrstr(const char *haystack, const char *needle)
{
	/* TODO: Implement strrstr(). */

	// Declare a pointer to store the address of the last found needle
	char *last_found = NULL;

	// Iterate each character of haystack
	for (size_t haystack_index = 0; haystack[haystack_index] != '\0'; haystack_index++) {
		// Declare a variable if we found the needle
		int needle_found = 1;

		// Iterate each character of needle
		for (size_t needle_index = 0; needle[needle_index] != '\0'; needle_index++) {
			// Check if the corespondent character in haystack exists
			if (haystack[haystack_index + needle_index] != '\0') {
				// Check if the characters aren't equal
				if (haystack[haystack_index + needle_index] != needle[needle_index]) {
					// Bad luck, we didn't find the needle
					needle_found = 0;
					break;
				}
			} else {
				// Haystack doesn't have enough characters to match needle anymore
				needle_found = 0;
				break;
			}
		}

		// Store the current address of the found needle
		if (needle_found) {
			last_found = (char *)(haystack + haystack_index);
		}
	}

	// Return the address of the last found needle or NULL if not found
	return last_found;
}

void *memcpy(void *destination, const void *source, size_t num)
{
	/* TODO: Implement memcpy(). */

	// Cast to unsigned char pointers
	unsigned char *dest = (unsigned char *)destination;
	const unsigned char *src = (const unsigned char *)source;

	// Copy num bytes from source to destination
	for (size_t count = 0; count < num; count++) {
		dest[count] = src[count];
	}

	// Return the destination pointer
	return destination;
}

void *memmove(void *destination, const void *source, size_t num)
{
	/* TODO: Implement memmove(). */

	// Cast to unsigned char pointers
	unsigned char *dest = (unsigned char *)destination;
	const unsigned char *src = (const unsigned char *)source;

	// Check if the destination is before source
	if (dest < src) {
		// Normal copy from beginning to end
		for (size_t count = 0; count < num; count++) {
			dest[count] = src[count];
		}
	} else if (dest > src) {
		// Copy from end to beginning to avoid overlap issues
		for (size_t count = num; count > 0; count--) {
			dest[count - 1] = src[count - 1];
		}
	}

	// Return the destination pointer
	return destination;
}

int memcmp(const void *ptr1, const void *ptr2, size_t num)
{
	/* TODO: Implement memcmp(). */

	// Cast to const unsigned char pointers
	const unsigned char *p1 = (const unsigned char *)ptr1;
	const unsigned char *p2 = (const unsigned char *)ptr2;

	// Iterate through num elements
	for (size_t count = 0; count < num; count++) {
		// Check the elements at current index
		if (p1[count] < p2[count]) {
			return -1;
		} else if (p1[count] > p2[count]) {
			return 1;
		}
	}

	// Return 0 if both are equal for num elements
	return 0;
}

void *memset(void *source, int value, size_t num)
{
	/* TODO: Implement memset(). */

	// Cast to unsigned char pointer
	unsigned char *src = (unsigned char *)source;

	// Set num bytes to value
	for (size_t count = 0; count < num; count++) {
		src[count] = (unsigned char)value;
	}

	// Return the source pointer
	return source;
}
