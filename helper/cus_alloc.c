#include "cus_alloc.h"

bool arena_is_aligned(const void* ptr, size_t alignment) {
  uintptr_t addr = (uintptr_t)ptr;
  return (addr & (alignment - 1)) == 0;
}

uintptr_t arena_align_foward(uintptr_t ptr, size_t align) {
  uintptr_t remainder = ptr % align;
  return remainder ? (ptr + (align - remainder)) : ptr;
}

bool arena_init(struct Arena* arena, size_t capacity) {
  arena->buf = xmalloc(capacity);
  if(!arena->buf) return false;
  arena->capacity = capacity;
  arena->offset = 0;
  return true;
}

void* arena_alloc_aligned(struct Arena* arena, size_t size, size_t align) {
  uintptr_t curr = (uintptr_t)arena->buf + arena->offset;
  uintptr_t aligned = arena_align_foward(curr, align);
  size_t new_offset = (size_t)(aligned - (uintptr_t)arena->buf) + size;

  if(new_offset > arena->capacity) {
    p_error("arena (out of memory)\n");
    xabort(EXIT_ARENA_ALLOC_FAIL);
  }
  arena->offset = new_offset;
  void* ptr = (void*)aligned;
  return ptr;
}

void arena_reset(struct Arena* arena) {
  arena->offset = 0;
}

void arena_destroy(struct Arena* arena) {
  xfree(arena->buf);
  arena->buf = NULL;
  arena->capacity = 0;
  arena->offset = 0;
}

void* arena_alloc(struct Arena* arena, size_t size) {
  return arena_alloc_aligned(arena, size, alignof(max_align_t));
}

void* xmalloc(size_t size) {
  errno = 0;
  void* ptr = malloc(size ? size : 1);
  if(!ptr) {
    if (errno == ENOMEM) {
      p_error("malloc (out of memory)\n");
    } else {
      p_error("malloc\n");
    }
    xabort(EXIT_MALLOC_FAIL);
  }
  return ptr;
}

void xfree(void* ptr) {
  if (!ptr) {
    p_error("already freed\n");
    xabort(EXIT_FREE_FAIL);
  }
  free(ptr);
}

