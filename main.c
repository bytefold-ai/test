/* 鐜舰闃熷垪婕旂ず锛氳鐩栨弧銆佺┖銆佸崟鍏冪礌銆佸閲?0銆佺粫鍥烇紝骞舵墦鍗版瘡姝ョ姸鎬併€?*/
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
    int step = 0;

    /* 1) 瀹归噺 0锛氬悎娉曠┖闃熷垪锛宲ush 鎭掑け璐?*/
    ring_queue_init(&q, zero_buf, 0);
    printf("[%d] cap0 push=%d empty=%d full=%d\n", ++step,
           (int)ring_queue_push(&q, 1), (int)ring_queue_is_empty(&q),
           (int)ring_queue_is_full(&q));

    /* 2) 鍗曞厓绱狅細push 1 涓紝peek 鐪嬪埌瀹冿紝pop 鍙栬蛋鍚庝负绌?*/
    ring_queue_init(&q, buf, CAP);
    printf("[%d] push=%d\n", ++step, (int)ring_queue_push(&q, 10));
    show(&q, "  single");
    printf("[%d] peek=%d\n", ++step, (int)ring_queue_peek(&q, &v)); printf("  peek v=%d\n", v);
    printf("[%d] pop=%d\n", ++step, (int)ring_queue_pop(&q, &v)); printf("  pop v=%d\n", v);
    show(&q, "  drained");

    /* 3) 绌洪槦鍒楀嚭闃燂細杩斿洖 false锛岃緭鍑哄€肩疆 0 */
    printf("[%d] pop_empty=%d\n", ++step, (int)ring_queue_pop(&q, &v)); printf("  v=%d\n", v);

    /* 4) 瑁呮弧锛氬墠 CAP 娆℃垚鍔燂紝鍐?push 澶辫触涓旀棫鏁版嵁涓嶈瑕嗙洊 */
    ring_queue_init(&q, buf, CAP);
    for (i = 0; i < CAP; i++) {
        printf("  push %zu=%d\n", i + 1, (int)ring_queue_push(&q, (int32_t)(i + 1)));
    }
    show(&q, "  full");
    printf("[%d] push_full=%d buf[0]=%d\n", ++step,
           (int)ring_queue_push(&q, 99), buf[0]);

    /* 5) 缁曞洖锛氬嚭闃?2 涓悗鍏ラ槦 2 涓紝鍐欐寚閽堝洖缁曪紝鍑洪槦椤哄簭淇濇寔鍏堣繘鍏堝嚭 */
    for (i = 0; i < 2; i++) {
        printf("  pop=%d\n", (int)ring_queue_pop(&q, &v)); printf("  v=%d\n", v);
    }
    printf("  push5=%d\n", (int)ring_queue_push(&q, 5)); printf("  push6=%d\n", (int)ring_queue_push(&q, 6));
    show(&q, "  after wrap");
    printf("[%d] drain order:\n", ++step);
    while (ring_queue_pop(&q, &v)) {
        printf("  %d\n", v);
    }
    show(&q, "  end");
    return 0;
}
