CC        = gcc
CFLAGS    = -Wall -Wextra -std=c99 -Iinclude

SRC_DIR   = src
BUILD_DIR = build
ASSETS_DIR = assets
TARGET    = $(BUILD_DIR)/noometernal

SOURCES   = $(wildcard $(SRC_DIR)/*.c)
OBJECTS   = $(SOURCES:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

# Your local static raylib
RAYLIB_LIB = lib/libraylib.a

# Detect OS
UNAME_S := $(shell uname -s)

# Default (empty)
RAYLIB_SYS_LIBS =

ifeq ($(UNAME_S),Linux)
    # Linux system libs for raylib
    RAYLIB_SYS_LIBS = -lGL -lm -lpthread -ldl -lrt -lX11
endif

ifeq ($(UNAME_S),Darwin)
    # macOS: use frameworks, not -lGL
    RAYLIB_SYS_LIBS = \
        -framework CoreVideo \
        -framework IOKit \
        -framework Cocoa \
        -framework OpenGL \
        -framework AudioToolbox \
        -framework CoreAudio
endif

all: $(TARGET)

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
