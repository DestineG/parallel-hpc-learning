CC = gcc

# 编译参数说明：
# -O3                 开启高级优化
# -march=native       使用当前机器支持的所有 CPU 指令集
# -mtune=native       针对本机 CPU 调整调度和性能
# -ftree-vectorize    允许 GCC 自动向量化循环
# -fstrict-aliasing   启用严格别名优化（对性能有帮助，但要小心指针别名问题）
# -std=c99            使用 C99 标准
# -Wall               打印所有常见警告
# -fopt-info-vec-optimized   输出循环是否被向量化的信息
# -mprefer-vector-width=256  提示编译器尽量用 256-bit 向量指令（AVX）
# -D_POSIX_C_SOURCE=199309L  启用 POSIX.1b（让 <time.h> 暴露 struct timespec / clock_gettime）
CFLAGS = -O3 \
         -march=native \
         -mtune=native \
         -ftree-vectorize \
         -fstrict-aliasing \
         -std=c99 \
         -Wall \
         -fopt-info-vec-optimized \
         -mprefer-vector-width=256 \
         -D_POSIX_C_SOURCE=199309L

# 目标程序名
TARGET = stream_triad

# 需要编译的目标文件
OBJS = stream_triad.o timer.o

# 默认目标：生成可执行文件
all: $(TARGET)

# 链接目标文件生成最终可执行程序
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

# 规则：把 .c 文件编译成 .o 文件
%.o: %.c
	$(CC) $(CFLAGS) -c $<

# 清理：删除目标文件和可执行程序
clean:
	rm -f $(OBJS) $(TARGET)
