# gostd — Simple C utilities

Overview
- gostd is a small, header-only-style collection of utility code (strings, dynamic arrays, arenas, temp allocator, memory helpers).
- Primary entry: [gostd.h](gostd.h). Include it with `#define GOSTD_IMPLEMENTATION` in one translation unit to enable implementations.

Build / Run tests
- The repository contains a [Makefile](Makefile). Build and run the unit tests with:
```c
make test
```

Quick usage
- Include the single header in your code:
```c
#include "gostd.h"   // use -Iinc when compiling (see Makefile)
```
- Example:
```c
#include "gostd.h"

int main(void) {
  str_t s = STR("  hello \n");
  str_t t = str_trim_space(s);                     // [`str_trim_space`](inc/str.h)
  if (str_has_prefix(t, STR("he"))) {              // [`str_has_prefix`](inc/str.h)
    // ...
  }
  return 0;
}
```

Key files
- [gostd.h](gostd.h) — top-level include (enables implementations with GOSTD_IMPLEMENTATION).
- [inc/str.h](inc/str.h) — string utilities and types.
- [inc/arena.h](inc/arena.h) — arena allocator type and functions.
- [inc/da.h](inc/da.h) — dynamic array (da macro and helpers).
- [inc/mem.h](inc/mem.h) — basic memory helpers.
- [inc/temp.h](inc/temp.h) — temporary allocator backed by an arena.
- [test.c](test.c) — unit tests demonstrating API usage.
- [Makefile](Makefile) — build rules used in this repo.

Important types and macros
- [`str_t`](inc/str.h) — string slice type.
- [`cstr_t`](inc/str.h) — NUL-terminated C string alias.
- [`STR(...)`](inc/str.h) — literal helper macro for constants.
- [`slice(...)`](inc/str.h) — create str_t from pointer+len.
- [`arena_t`](inc/arena.h) — arena allocator type.
- [`str_builder_t`](inc/str.h) — string builder type.
- `da(T)` and helpers (dynamic arrays) — see [`da`](inc/da.h).

Selected API (common functions)
- String operations:
  - [`str_trim_space`](inc/str.h)
  - [`str_trim_prefix`](inc/str.h)
  - [`str_trim_suffix`](inc/str.h)
  - [`str_compare`](inc/str.h)
  - [`str_index`](inc/str.h)
  - [`str_index_last`](inc/str.h)
  - [`str_replace`](inc/str.h)
  - [`str_repeat`](inc/str.h)
  - [`str_join`](inc/str.h)
  - [`str_fields`](inc/str.h)
  - [`str_lines`](inc/str.h)
  - [`str_to_cstr`](inc/str.h) / [`str_to_cstr_alloc`](inc/str.h)
- Allocators:
  - [`arena_alloc`](inc/arena.h), [`arena_free`](inc/arena.h)
  - [`temp_alloc`](inc/temp.h), [`temp_free`](inc/temp.h)
- Dynamic arrays:
  - [`da_append`](inc/da.h), [`da_cnt`](inc/da.h), [`da_free`](inc/da.h)
- Memory helpers:
  - [`mem_copy`](inc/mem.h), [`mem_zero`](inc/mem.h), [`mem_fill`](inc/mem.h)
- String builder:
  - [`str_builder_write`](inc/str.h)
  - [`str_builder_write_char`](inc/str.h)
  - [`str_builder_to_str_alloc`](inc/str.h)

Notes / memory model
- Many string helpers come in three allocation flavors:
  - arena-based (use an [`arena_t`](inc/arena.h) to allocate),
  - temp-based (fast short-lived allocations via [`temp_alloc`](inc/temp.h)),
  - alloc/free-based (`*_alloc` / `STR_FREE` for heap allocations).
- Use arenas for grouping many short allocations and releasing them with a single `arena_free`.
- Use `temp_alloc` for scratch buffers with lifetime limited to the current logical block.

Tests and examples
- See [test.c](test.c) for many usage examples and assertions demonstrating APIs such as [`str_compare`](inc/str.h), [`str_trim_space`](inc/str.h), [`str_replace`](inc/str.h), [`str_join`](inc/str.h), dynamic arrays and builder behavior.

Contact / extend
- To add new helpers, follow the style in the headers (function variants for arena/temp/alloc) and add tests to [test.c](test.c).
