#ifndef CUS_ALLOC_H
#define CUS_ALLOC_H

#include "helper.h"
#include <stdlib.h>
#include <stdint.h>

struct Arena {
  uint8_t *buf;
  size_t capacity;
  size_t offset;
};

bool arena_is_aligned(const void* ptr, size_t alignment);
uintptr_t arena_align_foward(uintptr_t ptr, size_t align);
bool arena_init(struct Arena* arena, size_t capacity);
void* arena_alloc_aligned(struct Arena* arena, size_t size, size_t align);
void* arena_alloc(struct Arena* arena, size_t size);
void arena_reset(struct Arena* arena);
void arena_destroy(struct Arena* arena);

void* xmalloc(size_t size);
void xfree(void* ptr);

#endif
