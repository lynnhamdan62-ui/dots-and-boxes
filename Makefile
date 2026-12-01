CC = gcc
CFLAGS = -Wall -Wextra -g -std=c99
TARGET = dotsandboxes
OBJS = main.o game.o ui.o bot.o

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c game.h ui.h bot.h
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f $(OBJS) $(TARGET)
