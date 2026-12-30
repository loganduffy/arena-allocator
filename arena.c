#include "arena.h"

#include <stdlib.h>

void *arena_alloc(Arena *arena, size_t size)
{
  size_t alignment = _Alignof(max_align_t);
  size_t remainder = arena->offset % alignment;
  size_t padding = remainder == 0 ? 0 : alignment - remainder;

  if (padding > arena->capacity - arena->offset) {
    return NULL;
  }

  size_t start = arena->offset + padding;

  if (size > arena->capacity - start) {
    return NULL;
  }

  void *result = arena->memory + start;
  arena->offset = start + size;

  return result;

}

int arena_init(Arena *arena, size_t capacity)
{
  arena->memory = malloc(capacity);

  if (arena->memory == NULL) {
    return 0;
  }

  arena->capacity = capacity;
  arena->offset = 0;

  return 1;
}
