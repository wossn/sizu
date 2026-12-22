# Makefile - build the Environmental Quiz with gcc (Linux / macOS / MinGW).
# Usage: make, then run ./quiz (quiz.exe on Windows MinGW).

CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra
TARGET  = quiz
SRCS    = main.c model.c account.c question.c quiz.c competition.c score.c detail.c storage.c ui.c common.c
OBJS    = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c common.h
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET).exe

.PHONY: all clean
