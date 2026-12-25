CC      = gcc
CFLAGS  = -Wall -Wextra -Werror -std=c11 -O2
LDFLAGS =

TARGET  = build/ttyTimer
SRCS    = src/main.c src/parse/parse.c 

all: $(TARGET)

$(TARGET): $(SRCS)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET) $(LDFLAGS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build/*

.PHONY: all run clean
