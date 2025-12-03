#ifndef GOSTD_H_
#define GOSTD_H_

#ifdef GOSTD_IMPLEMENTATION

#define MEM_IMPLEMENTATION
#define DA_IMPLEMENTATION
#define ARENA_IMPLEMENTATION
#define TEMP_IMPLEMENTATION
#define STR_IMPLEMENTATION

#endif  // GOSTD_IMPLEMENTATION

#include "arena.h"
#include "da.h"
#include "mem.h"
#include "str.h"
#include "temp.h"

#endif  // GOSTD_H_
