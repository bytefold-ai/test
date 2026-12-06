/* 环形队列演示：覆盖满、空、单元素、容量 0、绕回，并打印每步状态。*/
#include <inttypes.h>
#include <stdio.h>

#include "ring_queue.h"

#define CAP 4

static void show(const ring_queue *q, const char *tag)
{
    printf("%s: size=%zu empty=%d full=%d\n", tag,
           ring_queue_size(q), (int)ring_queue_is_empty(q),
           (int)ring_queue_is_full(q));
}

int main(void)
{
    static int32_t buf[CAP];
    static int32_t zero_buf[1];
    ring_queue q;
    int32_t v;
    size_t i;
    int32_t step = 0;

    /* 1) 容量 0：合法空队列，push 恒失败 */
    ring_queue_init(&q, zero_buf, 0);
    printf("[%" PRId32 "] cap0 push=%d empty=%d full=%d\n", ++step,
           (int)ring_queue_push(&q, 1), (int)ring_queue_is_empty(&q),
           (int)ring_queue_is_full(&q));

    /* 2) 单元素：push 1 个，peek 看到它，pop 取走后为空 */
    ring_queue_init(&q, buf, CAP);
    printf("[%" PRId32 "] push=%d\n", ++step, (int)ring_queue_push(&q, 10));
    show(&q, "  single");
    printf("[%" PRId32 "] peek=%d\n", ++step, (int)ring_queue_peek(&q, &v));
    printf("  peek v=%" PRId32 "\n", v);
    printf("[%" PRId32 "] pop=%d\n", ++step, (int)ring_queue_pop(&q, &v));
    printf("  pop v=%" PRId32 "\n", v);
    show(&q, "  drained");

    /* 3) 空队列出队：返回 false，输出值置 0 */
    printf("[%" PRId32 "] pop_empty=%d\n", ++step, (int)ring_queue_pop(&q, &v));
    printf("  v=%" PRId32 "\n", v);

    /* 4) 装满：前 CAP 次成功，再 push 失败且旧数据不被覆盖 */
    ring_queue_init(&q, buf, CAP);
    for (i = 0; i < CAP; i++) {
        printf("  push %zu=%d\n", i + 1, (int)ring_queue_push(&q, (int32_t)(i + 1)));
    }
    show(&q, "  full");
    printf("[%" PRId32 "] push_full=%d buf[0]=%" PRId32 "\n", ++step,
           (int)ring_queue_push(&q, 99), buf[0]);

    /* 5) 绕回：出队 2 个后入队 2 个，写指针回绕，出队顺序保持先进先出 */
    for (i = 0; i < 2; i++) {
        printf("  pop=%d\n", (int)ring_queue_pop(&q, &v));
        printf("  v=%" PRId32 "\n", v);
    }
    printf("  push5=%d\n", (int)ring_queue_push(&q, 5));
    printf("  push6=%d\n", (int)ring_queue_push(&q, 6));
    show(&q, "  after wrap");
    printf("[%" PRId32 "] drain order:\n", ++step);
    while (ring_queue_pop(&q, &v)) {
        printf("  %" PRId32 "\n", v);
    }
    show(&q, "  end");
    return 0;
}
