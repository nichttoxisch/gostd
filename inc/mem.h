#ifndef MEM_H_
#define MEM_H_

#include <stddef.h>

void mem_fill(void* ptr, unsigned char ch, size_t size);
void mem_zero(void* ptr, size_t size);
void mem_copy(void* dst, void* src, size_t size);

#endif  // MEM_H_

#ifdef MEM_IMPLEMENTATION

void mem_fill(void* ptr, unsigned char ch, size_t size) {
  for (size_t i = 0; i < size; i++) {
    ((unsigned char*)ptr)[i] = ch;
  }
}

void mem_zero(void* ptr, size_t size) { return mem_fill(ptr, 0, size); }

void mem_copy(void* dst, void* src, size_t size) {
  for (size_t i = 0; i < size; i++) {
    ((unsigned char*)dst)[i] = ((unsigned char*)src)[i];
  }
}

#endif  // MEM_IMPLEMENTATION
#undef MEM_IMPLEMENTATION