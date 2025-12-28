#include <stdio.h>
#include "base.c"

i32 main(i32 argc, char **argv) {
  printf("Hello world\n");
  Arena arena = ArenaAlloc(sizeof(i32) * 64);
  Array_i32 arr = make_array_i32(&arena, 64);
  for (i32 i = 63; i < 64*2; ++i) {
    array_i32_push(&arr, i);
  }
  i32 m = array_i32_min(&arr);
  i32 sum = array_i32_sum(&arr);
  printf("Arena size: %lu\n", arena.total_bytes);
  printf("Min item in an array: %d\n", m);
  printf("Sum of items in an array: %d\n", sum);
}
