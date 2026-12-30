#ifndef ARENA_H
#define ARENA_H

#include <stddef.h>
#include <stdlib.h>

typedef struct {
  unsigned char *memory;
  size_t capacity;
  size_t offset;
} Arena ;

void *arena_alloc(Arena *arena, size_t size);
int arena_init(Arena *arena, size_t capacity);

#endif
