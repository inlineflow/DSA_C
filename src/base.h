/* this header has been generated automatically
do not edit
generated at: 2025-12-27T16:25:56.160Z
corresponding C file: base.c */
#include <stdint.h>

typedef uint8_t u8;
typedef uint32_t u32;
typedef int32_t i32;
typedef int16_t i16;
typedef float f32;
typedef double f64;
typedef uint64_t u64;

typedef struct {
  u8 *mem;
  u64 total_bytes;
  u64 current_byte_pos;
} Arena;

typedef struct {
  i32 *first;
  u64 capacity;
  u64 length;
} Array_i32;



i32 array_i32_get(Array_i32 *arr, i32 index);
i32 array_i32_get(Array_i32 *arr, i32 index);
void ArenaPop(Arena *arena, u64 size);
i32 array_i32_get(Array_i32 *arr, i32 index);
void ArenaRelease(Arena *arena);
void ArenaPop(Arena *arena, u64 size);
void array_i32_push(Array_i32 *arr, i32 i);
i32 array_i32_get(Array_i32 *arr, i32 index);
Arena ArenaAlloc(u64 size);
void ArenaRelease(Arena *arena);
void ArenaClear(Arena *arena);
void ArenaPop(Arena *arena, u64 size);
Array_i32 make_array_i32(Arena *arena, u64 size);
void array_i32_push(Array_i32 *arr, i32 i);
i32 array_i32_min(Array_i32* arr);
i32 array_i32_get(Array_i32 *arr, i32 index);
i32 array_i32_sum(Array_i32* arr);