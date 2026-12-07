CC = gcc
CFLAGS = -Wall -Wextra -std=c89 -Iinclude
TARGET = BigChallenge
SCR_DIR = src
BUILD_DIR = build
SOURCE = $(wildcard $(SRC_DIR)/*.c)
OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SOURCES))

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET).exe

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	if not exist $(BULD_DIR) mkdir $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	del /Q $(BUILD_DIR)\*.o $(TARGET).exe 2>NUL

.PHONY: all clean
