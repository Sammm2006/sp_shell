CC      := gcc
CFLAGS  ?= -Wall -Wextra -std=gnu17 -g
LDFLAGS ?=

TARGET  := spsh
SRCS    := spsh.c buildin.c util.c
OBJS    := $(SRCS:.c=.o)
HDRS    := cell.h

.PHONY: all run clean debug release

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)

%.o: %.c $(HDRS)
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

# Address/UB sanitizers for catching memory bugs
debug: CFLAGS += -O0 -fsanitize=address,undefined
debug: LDFLAGS += -fsanitize=address,undefined
debug: clean $(TARGET)

release: CFLAGS := -Wall -Wextra -std=gnu17 -O2
release: clean $(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)
