CC        = gcc
CFLAGS    = -Wall -Wextra -std=c99 -Iinclude

# Path to the static raylib library you added
RAYLIB_LIB      = lib/libraylib.a

# System libs raylib needs (Linux)
RAYLIB_SYS_LIBS = -lGL -lm -lpthread -ldl -lrt -lX11

SRC_DIR   = src
BUILD_DIR = build
ASSETS_DIR = assets
TARGET    = $(BUILD_DIR)/noometernal

SOURCES   = $(wildcard $(SRC_DIR)/*.c)
OBJECTS   = $(SOURCES:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

all: $(TARGET)

# Link: objects + static raylib + system libs
$(TARGET): $(OBJECTS) $(RAYLIB_LIB)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(OBJECTS) $(RAYLIB_LIB) $(RAYLIB_SYS_LIBS) -o $(TARGET)
	@echo "Build complete: $(TARGET)"

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)

run: $(TARGET)
	cd $(dir $(TARGET)) && DISPLAY=:0 ./$(notdir $(TARGET))

.PHONY: all clean run
