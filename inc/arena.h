#ifndef ARENA_H_
#define ARENA_H_

#include <stddef.h>

#include "da.h"

#ifndef ARENA_BLOCK_CAPACITY
#define ARENA_BLOCK_CAPACITY (1024 * 4)
#endif

#ifndef ARENA_MALLOC
#include <stdlib.h>
#define ARENA_MALLOC malloc
#endif

#ifndef ARENA_ASSERT
#include <assert.h>
#define ARENA_ASSERT assert
#endif

typedef struct {
  char** allocated;
  char* current;
  size_t head;
} arena_t;

void* arena_alloc(arena_t* arena, size_t size);
void arena_free(arena_t* arena);

#endif

#ifdef ARENA_IMPLEMENTATION

void __arena_alloc_new_block(arena_t* arena) {
  arena->current = ARENA_MALLOC(ARENA_BLOCK_CAPACITY);
  ARENA_ASSERT(arena->current != NULL);
  mem_zero(arena->current, ARENA_BLOCK_CAPACITY);
  da_append(&arena->allocated, arena->current);
  arena->head = 0;
}

size_t __next_pow2(size_t x) {
  if (x <= 1) return 1;
  x--;
  x |= x >> 1;
  x |= x >> 2;
  x |= x >> 4;
  x |= x >> 8;
  x |= x >> 16;
  return x + 1;
}

// Will always return a zeroed memory location
void* arena_alloc(arena_t* arena, size_t size) {
  while (arena->head % 8 != 0) arena->head++;
  size = __next_pow2(size);
  ARENA_ASSERT(size < ARENA_BLOCK_CAPACITY);

  size_t capacity = ARENA_BLOCK_CAPACITY - arena->head;
  if (arena->current == NULL || capacity < size) {
    __arena_alloc_new_block(arena);
    return arena_alloc(arena, size);
  }

  void* ret = arena->current + arena->head;
  arena->head += size;
  return ret;
}

void arena_free(arena_t* arena) {
  for (int i = 0; i < da_cnt(arena->allocated); i++) {
    free(arena->allocated[i]);
  }
  da_free(arena->allocated);
}

#endif  // ARENA_IMPLEMENTATION
#undef ARENA_IMPLEMENTATION
