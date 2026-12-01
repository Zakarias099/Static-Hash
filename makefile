CC = gcc
CFLAGS = -std=c89 -pedantic-errors -Wall -Wextra -Werror -Wno-conversion -Wno-sign-conversion -I./include/
TARGET = ./output/main
SRCS := main.c \
		utils/char_manip.c \
		utils/file_loader.c \
		utils/status.c \
		utils/parser.c \
		utils/lexer.c \
		utils/parsing_error.c \
		utils/keyword_data.c \
		utils/vector.c \
		utils/grouping_buffer.c \
		utils/column_grouping.c \


HDRS = $(wildcard ./include/*.h)

all: $(TARGET)

debug: CFLAGS += -g
debug: $(TARGET)

$(TARGET): $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean debug
