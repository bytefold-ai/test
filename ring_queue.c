/* 环形（FIFO）队列实现：存储由调用方提供，无动态内存分配；
 * write_idx / read_idx 取模回绕构成环，用独立 count 区分空与满，无需牺牲槽位。
 */

#include "ring_queue.h"

/* 初始化：绑定调用方缓冲区并清空队列。capacity 为 0 合法，可重复调用重置队列。
 * 参数：q 队列对象（不可为 NULL）；buffer 存储区（元素个数 >= capacity，capacity 为 0 时可为 NULL）；
 *       capacity 缓冲区容量。无返回值。
 */
void ring_queue_init(ring_queue *q, int32_t *buffer, size_t capacity)
{
    q->buffer    = buffer;
    q->capacity  = capacity;
    q->write_idx = 0;
    q->read_idx  = 0;
    q->count     = 0;
}

/* 判断队列是否为空（count == 0）。 */
bool ring_queue_is_empty(const ring_queue *q)
{
    return q->count == 0;
}

/* 判断队列是否已满（count == capacity）。capacity 为 0 时空与满同时为真。 */
bool ring_queue_is_full(const ring_queue *q)
{
    return q->count == q->capacity;
}

/* 返回当前元素个数，范围 [0, capacity]。 */
size_t ring_queue_size(const ring_queue *q)
{
    return q->count;
}

/* 入队：把 value 写入队尾并前移队尾指针。
 * 返回 true 成功；false 表示队满（或 capacity 为 0），队列状态保持不变、不覆盖旧数据。
 */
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

/* 查看队首（不出队）：返回 true 成功；false 表示队列为空，此时把 *out 置 0。
 * 调用后队列状态完全不变，可反复 peek。
 */
bool ring_queue_peek(const ring_queue *q, int32_t *out)
{
    if (ring_queue_is_empty(q)) {
        *out = 0;
        return false;
    }
    *out = q->buffer[q->read_idx];
    return true;
}

/* 出队：取出队首、前移队首指针并减少元素个数。
 * 返回 true 成功；false 表示队列为空，此时把 *out 置 0。
 */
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
