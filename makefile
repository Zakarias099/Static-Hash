CC = gcc
CFLAGS = -std=c89 -pedantic-errors -Wall -Wextra -Werror -Wno-conversion -Wno-sign-conversion -I./include/
TARGET = ./output/main
SRCS := main.c \
		char_manip.c \
		file_loader.c \
		status.c \

HDRS = $(wildcard ./include/*.h)

all: $(TARGET)

$(TARGET): $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean
