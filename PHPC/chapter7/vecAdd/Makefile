CC = gcc

# 编译参数说明
CFLAGS = -O3 \
         -march=native \
         -mtune=native \
         -fstrict-aliasing \
         -fopt-info-loop-optimized \
         -Wall \
         -std=c99 \
         -D_POSIX_C_SOURCE=199309L \
         -fopenmp

# 如果命令行没有传递 TARGET，就默认用 vecAdd
TARGET ?= vecAdd

# 自动推导 OBJS：假设目标名对应的源码是 $(TARGET).c
OBJS = $(TARGET).o timer.o

# 默认目标
all: $(TARGET)

# 链接目标文件生成最终可执行程序
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

# 规则：把 .c 文件编译成 .o 文件
%.o: %.c
	$(CC) $(CFLAGS) -c $<

# 清理
clean:
	rm -f $(OBJS) $(TARGET)
