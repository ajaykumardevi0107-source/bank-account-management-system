CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2
TARGET = bank_system
SRCS = main.c bank_ops.c file_ops.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c bank.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) accounts.dat transactions.dat

.PHONY: all clean
