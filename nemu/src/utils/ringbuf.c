#include <common.h>

#ifdef CONFIG_ITRACE

RingBuf *init_rb(size_t capacity, const char *name) {
  RingBuf *rb = malloc(sizeof (RingBuf));
  Assert(rb, "failed to create ringbuffer");

  rb->capacity = capacity;
  rb->count = 0;
  rb->head = 0;
  rb->lines = calloc(capacity, sizeof (char *));
  Assert(rb->lines, "failed to create ringbuffer lines");

  Log("Create ringbuffer %s successfully", name);
  return rb;
}

void write_rb(RingBuf *rb, const char *text) {
  size_t pos = rb->head;

  if(rb->lines[pos] != NULL) { // 丢弃旧数据
    free(rb->lines[pos]);
  }

  rb->lines[pos] = strdup(text);

  rb->head = (rb->head + 1) % rb->capacity;

  if(rb->count < rb->capacity) {
    rb->count++;
  }
}

const char *read_rb(const RingBuf *rb, size_t index) {
  if(index >= rb->count) return NULL;

  size_t start = (rb->head + rb->capacity - rb->count) % rb->capacity;
  size_t pos = (start + index) % rb->capacity;

  return rb->lines[pos];
}

void print_rb(const RingBuf *rb) {
  if(rb->count == 0) {
    log_write("(empty)\n");
  }

   size_t start = (rb->head + rb->capacity - rb->count) % rb->capacity;

  for(size_t i=0; i < rb->count;i++) {
    size_t pos = (start + i) % rb->capacity;
    const char *line = rb->lines[pos];
    log_write("%s\n", line);
  }
}

void delete_rb(RingBuf *rb) {
  for(size_t i = 0; i < rb->capacity; i++) {
    if(rb->lines[i] != NULL) free(rb->lines[i]);
  }

  free(rb->lines);
  free(rb);
}
#endif