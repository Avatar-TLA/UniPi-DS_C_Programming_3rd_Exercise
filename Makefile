# Pizza System Makefile
CC = gcc
CFLAGS = -Wall -Wextra -std=c99
SRCDIR = src
BUILDDIR = build
OBJDIR = $(BUILDDIR)/obj

# Source files
CONSOLE_SOURCES = $(SRCDIR)/main.c $(SRCDIR)/utils.c $(SRCDIR)/startup.c $(SRCDIR)/admin.c \
                  $(SRCDIR)/notifications.c $(SRCDIR)/orders.c $(SRCDIR)/client.c \
                  $(SRCDIR)/client_operations.c $(SRCDIR)/order_system.c

GUI_SOURCES = $(SRCDIR)/gui_main.c

# Object files
CONSOLE_OBJECTS = $(CONSOLE_SOURCES:$(SRCDIR)/%.c=$(OBJDIR)/%.o)
GUI_OBJECTS = $(GUI_SOURCES:$(SRCDIR)/%.c=$(OBJDIR)/%.o)

# Executables
CONSOLE_TARGET = $(BUILDDIR)/pizza_system
GUI_TARGET = $(BUILDDIR)/pizza_system_gui

# Windows executable extension
ifeq ($(OS),Windows_NT)
    CONSOLE_TARGET := $(CONSOLE_TARGET).exe
    GUI_TARGET := $(GUI_TARGET).exe
    GUI_LDFLAGS = -mwindows -luser32 -lgdi32
else
    GUI_LDFLAGS = 
endif

.PHONY: all console gui clean directories

# Default target
all: console gui

# Console version
console: directories $(CONSOLE_TARGET)

# GUI version  
gui: directories $(GUI_TARGET)

# Create necessary directories
directories:
	@mkdir -p $(BUILDDIR)
	@mkdir -p $(OBJDIR)

# Console executable
$(CONSOLE_TARGET): $(CONSOLE_OBJECTS)
	@echo "Linking console version..."
	$(CC) $(CONSOLE_OBJECTS) -o $@
	@echo "Console build complete! Run: $@"

# GUI executable
$(GUI_TARGET): $(GUI_OBJECTS)
	@echo "Linking GUI version..."
	$(CC) $(GUI_OBJECTS) -o $@ $(GUI_LDFLAGS)
	@echo "GUI build complete! Run: $@"

# Compile source files to object files
$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

# Clean build artifacts
clean:
	@echo "Cleaning build artifacts..."
	@rm -rf $(BUILDDIR)
	@echo "Clean complete!"

# Help target
help:
	@echo "Available targets:"
	@echo "  all      - Build both console and GUI versions (default)"
	@echo "  console  - Build console version only"
	@echo "  gui      - Build GUI version only"
	@echo "  clean    - Remove all build artifacts"
	@echo "  help     - Show this help message"