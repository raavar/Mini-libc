// SPDX-License-Identifier: BSD-3-Clause

#include <internal/mm/mem_list.h>
#include <internal/types.h>
#include <internal/essentials.h>
#include <sys/mman.h>
#include <string.h>
#include <stdlib.h>

void *malloc(size_t size)
{
	/* TODO: Implement malloc(). */

	// Call mmap to allocate memory
	void *pointer = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

	// Check if mmap failed
	if (pointer == MAP_FAILED) {
		return NULL;
	}

	// Add the allocated memory to the mem_list
	if (mem_list_add(pointer, size) != 0) {
		// If adding to mem_list failed, unmap memory and return NULL
		munmap(pointer, size);
		return NULL;
	}

	// Return the pointer to the allocated memory
	return pointer;
}

void *calloc(size_t nmemb, size_t size)
{
	/* TODO: Implement calloc(). */

	// Calculate the total size
	size_t total_size = nmemb * size;

	// Call malloc to allocate memory
	void *pointer = malloc(total_size);

	// Check if malloc failed and return NULL if failed
	if (pointer == NULL) {
		return NULL;
	}

	// Initialize allocated memory to zero
	memset(pointer, 0, total_size);

	// Return the pointer to the allocated and initialized with zero memory
	return pointer;
}

void free(void *ptr)
{
	/* TODO: Implement free(). */

	// Search the ptr in the mem_list
	struct mem_list *item_node = mem_list_find(ptr);

	// If not found, do nothing and return
	if (item_node == NULL) {
		return;
	}

	// Call munmap to free the memory
	munmap(item_node->start, item_node->len);

	// Remove the item from the mem_list
	mem_list_del(ptr);
}

void *realloc(void *ptr, size_t size)
{
	/* TODO: Implement realloc(). */

	// Search the ptr in the mem_list
	struct mem_list *item_node = mem_list_find(ptr);

	// If not found, call malloc to allocate memory
	if (item_node == NULL) {
		return malloc(size);
	}

	// Call mremap to resize the memory block
	void *new_pointer = mremap(item_node->start, item_node->len, size, MREMAP_MAYMOVE);

	// Check if mremap failed and return NULL if failed
	if (new_pointer == MAP_FAILED) {
		return NULL;
	}

	// Remove the old pointer from the mem_list
	mem_list_del(ptr);

	// Add the new pointer with the new size to the mem_list
	if (mem_list_add(new_pointer, size) != 0) {
		// If adding to mem_list failed, unmap memory and return NULL
		munmap(new_pointer, size);
		return NULL;
	}

	// Return the new pointer
	return new_pointer;
}

void *reallocarray(void *ptr, size_t nmemb, size_t size)
{
	/* TODO: Implement reallocarray(). */

	// Calculate the total size
	size_t total_size = nmemb * size;

	// Call realloc to resize the memory block
	void *new_pointer = realloc(ptr, total_size);

	// Return the new pointer or NULL if realloc failed
	return new_pointer;
}
