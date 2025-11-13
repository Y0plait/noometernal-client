CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -Iinclude

SRC_DIR    = src
BUILD_DIR  = build
ASSETS_DIR = assets
TARGET     = $(BUILD_DIR)/noometernal

SOURCES    = $(wildcard $(SRC_DIR)/*.c)
OBJECTS    = $(SOURCES:.c=.o)

# ---------- raylib as submodule ----------
RAYLIB_DIR     = lib/raylib
RAYLIB_SRC_DIR = $(RAYLIB_DIR)/src
RAYLIB_LIB     = $(RAYLIB_SRC_DIR)/libraylib.a

# We need raylib headers
CFLAGS += -I$(RAYLIB_SRC_DIR) -DPLATFORM_DESKTOP -DGRAPHICS_API_OPENGL_33

UNAME_S := $(shell uname -s)

RAYLIB_SYS_LIBS =

ifeq ($(UNAME_S),Linux)
	RAYLIB_SYS_LIBS = -lGL -lm -lpthread -ldl -lrt -lX11
endif

ifeq ($(UNAME_S),Darwin)
	RAYLIB_SYS_LIBS = \
		-framework CoreVideo \
		-framework IOKit \
		-framework Cocoa \
		-framework OpenGL \
		-framework AudioToolbox \
		-framework CoreAudio
endif

# ---------- Default target ----------
all: build-all

# ---------- Build raylib ----------
build-lib: $(RAYLIB_LIB)

$(RAYLIB_LIB):
	$(MAKE) -C $(RAYLIB_SRC_DIR) PLATFORM=PLATFORM_DESKTOP

# ---------- Build project (+ raylib first) ----------
build-all: $(RAYLIB_LIB) $(TARGET)

$(TARGET): $(OBJECTS) $(RAYLIB_LIB)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(OBJECTS) $(RAYLIB_LIB) $(RAYLIB_SYS_LIBS) -o $(TARGET)
	@echo "Build complete: $(TARGET)"

# ---------- Compile .c → .o directly in src/ ----------
$(SRC_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# ---------- CLEAN ----------
clean:
	rm -f $(SRC_DIR)/*.o
	rm -rf $(BUILD_DIR)

clean-lib:
	$(MAKE) -C $(RAYLIB_SRC_DIR) clean || true

clean-all: clean
	$(MAKE) -C $(RAYLIB_SRC_DIR) clean || true

# ---------- RUN ----------
run: $(TARGET)
	./$(TARGET)

.PHONY: all build-all build-lib clean clean-lib clean-all run
