#ifndef DA_H_
#define DA_H_

#ifndef DA_INITIAL_CAPACITY
#define DA_INITIAL_CAPACITY 8
#endif

#define da(T) T*

typedef struct {
  int cap;
  int cnt;
} __da_hdr_t;

#define da_hdr(da) ((da) == NULL ? NULL : ((__da_hdr_t*)(da)) - 1)
#define da_hdr_unafe(da) (((__da_hdr_t*)(da)) - 1)
#define da_cap(da) ((da) == NULL ? 0 : da_hdr(da)->cap)
#define da_cnt(da) ((da) == NULL ? 0 : da_hdr(da)->cnt)
#define da_cnt_unsafe(da) (da_hdr(da)->cnt)
#define da_free(da) \
  if (da) free(da_hdr_unafe(da))

void* __da_alloc(int cap, int item_size);
void* __da_realloc(void* da, int new_cap, int item_size);

#define da_append(da, v)                                       \
  do {                                                         \
    if (*(da) == NULL)                                         \
      *(da) = __da_alloc(DA_INITIAL_CAPACITY, sizeof(**(da))); \
    if (da_cnt(*da) >= da_cap(*da)) {                          \
      size_t cap = da_cap(*da) + da_cap(*(da)) / 2;            \
      *(da) = __da_realloc(*(da), cap, sizeof(**(da)));        \
    }                                                          \
    (*(da))[da_cnt_unsafe(*(da))++] = v;                       \
  } while (0)

#endif  // DA_H_

#ifdef DA_IMPLEMENTATION

#ifndef DA_MALLOC
#undef DA_MALLOC
#undef DA_FREE
#include <stdlib.h>
#define DA_MALLOC malloc
#define DA_FREE free
#else
#ifndef DA_FREE
#error "DA_FREE must be defined with DA_MALLOC"
#endif
#endif

#include "mem.h"

void* __da_alloc(int cap, int item_size) {
  __da_hdr_t* hdr = DA_MALLOC(sizeof(__da_hdr_t) + cap * item_size);
  hdr->cap = cap;
  hdr->cnt = 0;
  void* da = (void*)(hdr + 1);
  return da;
}

void* __da_realloc(void* da, int new_cap, int item_size) {
  __da_hdr_t* hdr = da_hdr(da);
  __da_hdr_t* hdr_new = DA_MALLOC(sizeof(__da_hdr_t) + new_cap * item_size);
  mem_copy(hdr_new, hdr, sizeof(__da_hdr_t) + hdr->cnt * item_size);
  DA_FREE(hdr);
  hdr_new->cap = new_cap;
  return (void*)(hdr_new + 1);
}

#endif  // DA_IMPLEMENTATION
#undef DA_IMPLEMENTATION