CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -g
TARGET = campeonato
SRCS = main.c team.c teamlist.c match.c matchlist.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean