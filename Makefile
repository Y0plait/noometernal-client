CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -Iinclude

SRC_DIR   = src
BUILD_DIR = build
ASSETS_DIR = assets
TARGET    = $(BUILD_DIR)/noometernal

SOURCES   = $(wildcard $(SRC_DIR)/*.c)
OBJECTS   = $(SOURCES:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

# ---------- raylib as submodule ----------
RAYLIB_DIR = lib/raylib
RAYLIB_SRC_DIR = $(RAYLIB_DIR)/src
RAYLIB_LIB = $(RAYLIB_SRC_DIR)/libraylib.a

# We need raylib headers
CFLAGS += -I$(RAYLIB_SRC_DIR) -DPLATFORM_DESKTOP -DGRAPHICS_API_OPENGL_33

# Detect OS for system libs
UNAME_S := $(shell uname -s)

RAYLIB_SYS_LIBS =

ifeq ($(UNAME_S),Linux)
    # Ubuntu / other Linux
    RAYLIB_SYS_LIBS = -lGL -lm -lpthread -ldl -lrt -lX11
endif

ifeq ($(UNAME_S),Darwin)
    # macOS (Intel + Apple Silicon)
    RAYLIB_SYS_LIBS = \
        -framework CoreVideo \
        -framework IOKit \
        -framework Cocoa \
        -framework OpenGL \
        -framework AudioToolbox \
        -framework CoreAudio
endif

# ---------- Targets ----------

all: $(TARGET)

# Link: your objects + raylib static lib + system libs
$(TARGET): $(OBJECTS) $(RAYLIB_LIB)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(OBJECTS) $(RAYLIB_LIB) $(RAYLIB_SYS_LIBS) -o $(TARGET)
	@echo "Build complete: $(TARGET)"

# Your game sources
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Build raylib using its own Makefile
$(RAYLIB_LIB):
	$(MAKE) -C $(RAYLIB_SRC_DIR) PLATFORM=PLATFORM_DESKTOP

clean:
	rm -rf $(BUILD_DIR)
	$(MAKE) -C $(RAYLIB_SRC_DIR) clean || true

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
