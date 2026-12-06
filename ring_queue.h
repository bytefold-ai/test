#ifndef RING_QUEUE_H
#define RING_QUEUE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* 环形队列：缓冲区由调用方提供（静态数组即可），内部不做任何动态内存分配。
 * 元素类型固定为 int32_t。capacity 为 0 时是合法的空队列，push 恒失败。 */
typedef struct {
    int32_t *buffer;     /* 调用方提供的存储，容量 = capacity */
    size_t   capacity;   /* 缓冲区元素个数，运行期固定 */
    size_t   write_idx;  /* 下一个写入位置 */
    size_t   read_idx;   /* 下一个读出位置 */
    size_t   count;      /* 当前元素个数 */
} ring_queue;

/* 初始化：绑定调用方缓冲区，队列清空。capacity 为 0 合法。 */
void ring_queue_init(ring_queue *q, int32_t *buffer, size_t capacity);

/* 状态查询。 */
bool ring_queue_is_empty(const ring_queue *q);
bool ring_queue_is_full(const ring_queue *q);

/* 当前元素个数。 */
size_t ring_queue_size(const ring_queue *q);

/* 入队：满时返回 false 且不覆盖旧数据；capacity 为 0 时恒返回 false。 */
bool ring_queue_push(ring_queue *q, int32_t value);

/* 查看队首（不出队）：空时返回 false 并把 *out 置 0。 */
bool ring_queue_peek(const ring_queue *q, int32_t *out);

/* 出队：空时返回 false 并把 *out 置 0。 */
bool ring_queue_pop(ring_queue *q, int32_t *out);

#endif /* RING_QUEUE_H */
