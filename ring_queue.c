#include "ring_queue.h"

void ring_queue_init(ring_queue *q, int32_t *buffer, size_t capacity)
{
    q->buffer     = buffer;
    q->capacity   = capacity;
    q->write_idx  = 0;
    q->read_idx   = 0;
    q->count      = 0;
}

bool ring_queue_is_empty(const ring_queue *q)
{
    return q->count == 0;
}

bool ring_queue_is_full(const ring_queue *q)
{
    return q->count == q->capacity;
}

size_t ring_queue_size(const ring_queue *q)
{
    return q->count;
}

bool ring_queue_push(ring_queue *q, int32_t value)
{
    if (ring_queue_is_full(q)) {
        return false;
    }
    q->buffer[q->write_idx] = value;
    q->write_idx = (q->write_idx + 1) % q->capacity;
    q->count++;
    return true;
}

bool ring_queue_peek(const ring_queue *q, int32_t *out)
{
    if (ring_queue_is_empty(q)) {
        *out = 0;
        return false;
    }
    *out = q->buffer[q->read_idx];
    return true;
}

bool ring_queue_pop(ring_queue *q, int32_t *out)
{
    if (ring_queue_is_empty(q)) {
        *out = 0;
        return false;
    }
    *out = q->buffer[q->read_idx];
    q->read_idx = (q->read_idx + 1) % q->capacity;
    q->count--;
    return true;
}
