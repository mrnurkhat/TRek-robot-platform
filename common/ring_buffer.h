/*
    File: ws/common/ring_buffer.h
*/

#ifndef RING_BUFF_H
#define RING_BUFF_H

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    uint8_t *buffer;
    size_t size;
    volatile size_t head;
    volatile size_t tail;
} ring_buffer_t;

// Size must be a power of 2 and at least 2
static inline bool  rb_init(ring_buffer_t *rb, uint8_t *buf, size_t size) {
    if (!rb || !buf || size < 2) return false;
    if ((size & (size - 1)) != 0) return false;
    rb->buffer = buf;
    rb->size = size;
    rb->head = 0;
    rb->tail = 0;
    return true;
}

static inline bool rb_is_empty(ring_buffer_t *rb) {
    return (!rb || !rb->buffer || rb->head == rb->tail);
}

static inline bool rb_is_full(ring_buffer_t *rb) {
    if (!rb || !rb->buffer) return false;
    return ((rb->head + 1) & (rb->size - 1)) == rb->tail;
}

static inline bool rb_push(ring_buffer_t *rb, uint8_t byte) {
    if (!rb) return false;
    
    size_t next = (rb->head + 1) & (rb->size - 1);
    if (next == rb->tail) return false;

    rb->buffer[rb->head] = byte;
    rb->head = next;
    return true;
}

static inline bool rb_pop(ring_buffer_t *rb, uint8_t *byte) {
    if (!rb || !byte) return false;
    if (rb_is_empty(rb)) return false;

    *byte = rb->buffer[rb->tail];
    rb->tail = (rb->tail + 1) & (rb->size - 1);
    return true;
}

static inline size_t rb_available(ring_buffer_t *rb) {
    if (!rb) return 0;

    if (rb->head >= rb->tail)
        return rb->head - rb->tail;

    return rb->size - rb->tail + rb->head;
} 

static inline void rb_clear(ring_buffer_t *rb) {
    if (!rb) return;

    rb->head = rb->tail = 0;
}

#endif