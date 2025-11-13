CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -Iinclude
LDFLAGS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

SRC_DIR = src
BUILD_DIR = build
ASSETS_DIR = assets
TARGET = $(BUILD_DIR)/noometernal

# Liste explicite des fichiers sources (exclure main.c, utiliser main_new.c)
SOURCES = $(SRC_DIR)/main_new.c $(SRC_DIR)/ui.c $(SRC_DIR)/game_logic.c
OBJECTS = $(SOURCES:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS)
	@echo "Build complete: $(TARGET)"

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)

run: $(TARGET)
	cd $(dir $(TARGET)) && DISPLAY=:0 ./$(notdir $(TARGET))

.PHONY: all clean run
