#include <common.h>
#include <utils.h>
#include <stdlib.h>
#include <stdarg.h>

RingBuf *init_rb(size_t capacity, const char *name) {
  RingBuf *rb = (RingBuf *) malloc(sizeof(RingBuf));
  Assert(rb, "failed to create ringbuf");

  rb->capacity = capacity;
  rb->count = 0;
  rb->head = 0;
  strcpy(rb->name, name);
  rb->lines = (char **) calloc(capacity, sizeof(char *));
  Assert(rb->lines, "failed to create ringbuffer lines");

  Log("Create ringbuf %s successfully", name);
  return rb;
}

void write_rb(RingBuf *rb, const char *fmt, ...) {
  size_t pos = rb->head;

  va_list args;
  va_start(args, fmt);
  int len = vsnprintf(NULL, 0, fmt, args);
  va_end(args);
  Assert(len > 0, "Failed to write ringbuf");

  char *buf = (char *) malloc(len + 1);

  va_start(args, fmt);
  vsnprintf(buf, len + 1, fmt, args);
  va_end(args);

  if (rb->lines[pos] != NULL) { // 丢弃旧数据
    free(rb->lines[pos]);
  }

  rb->lines[pos] = buf;

  rb->head = (rb->head + 1) % rb->capacity;

  if (rb->count < rb->capacity) {
    rb->count++;
  }
}

const char *read_rb(const RingBuf *rb, size_t index) {
  if (index >= rb->count) return NULL;

  size_t start = (rb->head + rb->capacity - rb->count) % rb->capacity;
  size_t pos = (start + index) % rb->capacity;

  return rb->lines[pos];
}

void delete_rb(RingBuf *rb) {
  for (size_t i = 0; i < rb->capacity; i++) {
    if (rb->lines[i] != NULL) free(rb->lines[i]);
  }
  Log("Delete ringbuf %s", rb->name);
  free(rb->lines);
  free(rb);
}

void print_rb(const RingBuf *rb) {
  if (rb->count == 0) {
    printf("(empty)\n");
    return;
  }

  printf("------------ instruction ringbuf ------------\n");
  size_t i;
  for (i = 0; i < rb->count - 1; i++) {
    printf("%s\n", read_rb(rb, i));
  }
  printf(ANSI_FG_RED "%s" ANSI_NONE "\n", read_rb(rb, i));
}