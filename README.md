# test

## dev test

## 环形队列（DEM2-1）

`ring_queue.h` / `ring_queue.c`：先进先出的环形队列，`main.c` 是覆盖满、空、单元素、容量 0、绕回的演示程序。

### 两条硬性约束

1. **无动态内存**：队列不做任何 `malloc`/`calloc`/`realloc`/`free`。存储由调用方提供（例如静态数组），`ring_queue_init(q, buffer, capacity)` 只绑定指针，容量运行期固定。
2. **不用原始类型**：只用 `stdint.h` 的定宽类型（`int32_t`、`size_t`、`bool`），格式化输出用 `inttypes.h` 的 `PRId32`。

### 接口

| 函数 | 行为 |
| --- | --- |
| `ring_queue_init(q, buffer, capacity)` | 绑定调用方缓冲区并清空队列；`capacity == 0` 合法 |
| `ring_queue_is_empty(q)` / `ring_queue_is_full(q)` | 空：`count == 0`；满：`count == capacity` |
| `ring_queue_size(q)` | 当前元素个数 |
| `ring_queue_push(q, value)` | 未满则写入并推进写下标；满时返回 `false`，旧数据不被覆盖 |
| `ring_queue_peek(q, out)` | 查看队首不出队；空时返回 `false` 且 `*out = 0` |
| `ring_queue_pop(q, out)` | 读出队首并推进读下标（对容量取模，自动绕回）；空时返回 `false` 且 `*out = 0` |

元素类型固定为 `int32_t`。

### 编译与运行

```
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror -o ring_queue.exe ring_queue.c main.c
./ring_queue.exe
```

本机验证使用 MinGW-w64 GCC 16.2.0（`gcc --version`），编译参数与 CI 完全一致（`-std=c11 -Wall -Wextra -Wpedantic -Werror`）。要求零警告（`-Werror` 会把任何警告变成错误），退出码 0；演示输出依次验证容量 0、单元素、空队列出队、装满后拒绝写入、绕回后仍先进先出。
