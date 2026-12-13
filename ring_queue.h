#ifndef RING_QUEUE_H  /* 包含保护：头文件被多次包含时只展开一次 */
#define RING_QUEUE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* 环形队列类型：缓冲区由调用方提供（静态数组即可），内部不做动态内存分配。
 * 元素类型固定为 int32_t；capacity 为 0 时是合法的空队列，push 恒失败。
 * 队满时丢弃新数据，不覆盖最旧元素。非线程安全，多线程需调用方自行加锁。
 */
typedef struct {
    int32_t *buffer;     /* 调用方提供的存储，容量 = capacity */
    size_t   capacity;   /* 缓冲区元素个数，运行期固定 */
    size_t   write_idx;  /* 下一个写入位置，取值 [0, capacity) */
    size_t   read_idx;   /* 下一个读出位置，取值 [0, capacity) */
    size_t   count;      /* 当前元素个数，取值 [0, capacity]，用于判定空/满 */
} ring_queue;

/* 初始化：绑定调用方缓冲区并清空队列。capacity 为 0 合法，可重复调用重置队列。
 * 参数：q 队列对象（不可为 NULL）；buffer 存储区（元素个数 >= capacity，capacity 为 0 时可为 NULL）；
 *       capacity 缓冲区容量。无返回值。
 */
void ring_queue_init(ring_queue *q, int32_t *buffer, size_t capacity);

/* 判断队列是否为空（count == 0）。 */
bool ring_queue_is_empty(const ring_queue *q);

/* 判断队列是否已满（count == capacity）；capacity 为 0 时空与满同时为真。 */
bool ring_queue_is_full(const ring_queue *q);

/* 返回当前元素个数，范围 [0, capacity]。 */
size_t ring_queue_size(const ring_queue *q);

/* 入队：把 value 追加到队尾。返回 true 成功；false 表示队满（或 capacity 为 0），不覆盖旧数据。 */
bool ring_queue_push(ring_queue *q, int32_t value);

/* 查看队首（不出队）。返回 true 成功；false 表示队列为空，此时把 *out 置 0。 */
bool ring_queue_peek(const ring_queue *q, int32_t *out);

/* 出队：取出队首并前移队首指针。返回 true 成功；false 表示队列为空，此时把 *out 置 0。 */
bool ring_queue_pop(ring_queue *q, int32_t *out);

#endif /* RING_QUEUE_H */
