#ifndef TEMP_H_
#define TEMP_H_

#include "arena.h"
#include "str.h"

void* temp_alloc(size_t size);
void temp_free(void* ptr);

#endif  // TEMP_H_

#ifdef TEMP_IMPLEMENTATION

static arena_t temp = {0};

void* temp_alloc(size_t size) { return arena_alloc(&temp, size); }
void temp_free(void* ptr) { (void)ptr; }

#endif
#undef TEMP_IMPLEMENTATION
