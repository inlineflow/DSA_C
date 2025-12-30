#include <sys/mman.h>
#include <limits.h>
#include "base.h"
#include <assert.h>


//
// typedef void* (*AllocFn)(void* self, i32 size);
// typedef void  (*FreeFn)(void* self, void* ptr);
//
// typedef struct {
//   void* data;
//   AllocFn alloc;
//   FreeFn free;
// } Allocator;

// typedef struct {
//   u8 *mem;
//   u64 total_bytes;
//   u64 current_byte_pos;
// } Arena;

Arena ArenaAlloc(u64 size) {
  void* mem = mmap(0, size, PROT_WRITE | PROT_READ,
                     MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
  Arena arena = {
    .mem = (u8*)mem,
    .total_bytes = size,
    .current_byte_pos = 0,
  };

  return arena;
}

void ArenaRelease(Arena *arena) {
    munmap(arena->mem, arena->total_bytes);
}

void ArenaClear(Arena *arena) {
  arena->current_byte_pos = 0;
}

void ArenaPop(Arena *arena, u64 size) {
  if (arena->current_byte_pos < size) {
    arena->current_byte_pos = 0;
    return;
  } 

  arena->current_byte_pos -= size;
  return;
}

void* ArenaPush(Arena *arena, u64 size) {
  if (arena->total_bytes - arena->current_byte_pos < size) {
    return NULL;
  }

  u8* ret = arena->mem + arena->current_byte_pos;
  arena->current_byte_pos += size;

  return (void*)ret;
}

void* ArenaPushZero(Arena *arena, u64 size) {
  if (arena->total_bytes - arena->current_byte_pos < size) {
    return NULL;
  }

  u8* start = arena->mem + arena->current_byte_pos;
  u8* iter = start + 1;
  for (u64 i = 0; i < size; ++i) {
    *iter++ = 0;
  }

  return start;
}

#define PushArray(arena, type, count) (type* )ArenaPush((arena), sizeof(type)*(count))
#define PushArrayZero(arena, type, count) (type* )ArenaPushZero((arena), sizeof(type)*(count))
#define PushStruct(arena, type) PushArray((arena), (type), 1)
#define PushStructZero(arena, type) PushArrayZero((arena), (type), 1)


Array_i32 make_array_i32(Arena *arena, u64 size) {
  i32* mem = PushArray(arena, i32, size);
  Array_i32 arr = {
    .first = mem,
    .capacity = size,
    .length = 0,
  };

  return arr;
}

void array_i32_push(Array_i32 *arr, i32 i) {
  if (arr->length >= arr->capacity) {
    return;
  }

  arr->first[arr->length] = i;
  arr->length++;
}

i32 array_i32_min(Array_i32* arr) {
  i32 m = INT_MAX;
  for (u64 i = 0; i < arr->length; ++i) {
    if (arr->first[i] < m) {
      m = arr->first[i];
    }
  }

  return m;
}

i32 array_i32_get(Array_i32 *arr, i32 index) {
  #ifdef DEBUG
  if (index < 0 && index >= arr->length) {
    assert(1 == 2);
  }
  #endif

  return arr->first[index];
}

i32 array_i32_sum(Array_i32* arr) {
  i32 sum = 0;

  for (u64 i = 0; i < arr->length; ++i) {
    sum += array_i32_get(arr, i);
  }

  return sum;
}
