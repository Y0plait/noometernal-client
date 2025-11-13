#**************************************************************************************************
#
#   Makefile pour le client du jeu de NIM avec raylib et raygui
#
#**************************************************************************************************

# Configuration du compilateur
CC = gcc
CFLAGS = -O2 -Wall -Wno-missing-braces -I. -Iinclude

# Bibliothèques raylib à lier (Windows)
LDFLAGS = -lraylib -lopengl32 -lgdi32 -lwinmm

# Répertoires
SRC_DIR = src
OUTPUT_DIR = output
INCLUDE_DIR = include

# Fichiers sources et exécutable
SOURCES = $(SRC_DIR)/main.c
TARGET = $(OUTPUT_DIR)/nim_client.exe

# Règle par défaut
.PHONY: all
all: $(TARGET)

# Compilation de l'exécutable
$(TARGET): $(SOURCES)
	@echo "Compilation du client du jeu de NIM..."
	$(CC) $(SOURCES) -o $(TARGET) $(CFLAGS) $(LDFLAGS)
	@echo "Compilation terminée! Exécutable: $(TARGET)"

# Nettoyage
.PHONY: clean
clean:
	@echo "Nettoyage des fichiers compilés..."
	del /Q $(OUTPUT_DIR)\*.exe 2>NUL || exit 0
	@echo "Nettoyage terminé!"

# Exécution
.PHONY: run
run: $(TARGET)
	@echo "Lancement du jeu..."
	$(TARGET)

# Aide
.PHONY: help
help:
	@echo "Makefile pour le jeu de NIM - Client"
	@echo "-----------------------------------"
	@echo "make        - Compiler le projet"
	@echo "make run    - Compiler et lancer le jeu"
	@echo "make clean  - Nettoyer les fichiers compilés"
	@echo "make help   - Afficher cette aide"
