# Makefile for Countdown Penguin Timer

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -O2
LIBS = -lncurses

# Installation directories
PREFIX ?= /usr/local
BINDIR = $(PREFIX)/bin
MANDIR = $(PREFIX)/share/man/man1

# Binary name
TARGET = countdown-penguin

# Source files
SRC = countdown-penguin.c

# Default target
all: $(TARGET)

# Build the countdown binary
$(TARGET): $(SRC)
	@echo "Building $(TARGET)..."
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) $(LIBS)
	@echo "Build complete!"

# Install the binary
install: $(TARGET)
	@echo "Installing $(TARGET) to $(DESTDIR)$(BINDIR)..."
	install -d $(DESTDIR)$(BINDIR)
	install -m 755 $(TARGET) $(DESTDIR)$(BINDIR)/$(TARGET)
	@echo "Installation complete!"
	@echo "You can now run: $(TARGET) <time> [-title \"Your Title\"]"

# Uninstall the binary
uninstall:
	@echo "Uninstalling $(TARGET) from $(DESTDIR)$(BINDIR)..."
	rm -f $(DESTDIR)$(BINDIR)/$(TARGET)
	@echo "Uninstall complete!"

# Clean build artifacts
clean:
	@echo "Cleaning build artifacts..."
	rm -f $(TARGET)
	@echo "Clean complete!"

# Check dependencies
check-deps:
	@echo "Checking for required dependencies..."
	@command -v $(CC) >/dev/null 2>&1 || { echo "Error: gcc not found. Install with: sudo apt-get install gcc"; exit 1; }
	@ldconfig -p | grep ncurses >/dev/null 2>&1 || { echo "Error: ncurses not found. Install with: sudo apt-get install libncurses5-dev"; exit 1; }
	@echo "All dependencies satisfied!"

# Help target
help:
	@echo "Countdown Penguin Timer - Makefile"
	@echo ""
	@echo "Available targets:"
	@echo "  make              - Build the countdown binary"
	@echo "  make install      - Install to $(BINDIR) (requires sudo)"
	@echo "  make uninstall    - Remove from $(BINDIR) (requires sudo)"
	@echo "  make clean        - Remove build artifacts"
	@echo "  make check-deps   - Check for required dependencies"
	@echo "  make help         - Show this help message"
	@echo ""
	@echo "Installation options:"
	@echo "  PREFIX=/custom/path make install  - Install to custom location"
	@echo ""
	@echo "Examples:"
	@echo "  make && sudo make install"
	@echo "  PREFIX=~/.local make install"

.PHONY: all install uninstall clean check-deps help