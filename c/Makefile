CC = clang
CFLAGS = -Wall -g
LDFLAGS =

TARGET = bf
BUILD_DIR = build

SRCS = main.c
OBJS = $(SRCS:%.c=$(BUILD_DIR)/%.o)

TARGET_PATH = $(BUILD_DIR)/$(TARGET)

.PHONY: all clean run

all: $(TARGET_PATH)

$(TARGET_PATH): $(OBJS)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c -o $@ $<

run: all
	./$(TARGET_PATH)

clean:
	rm -rf $(BUILD_DIR)
