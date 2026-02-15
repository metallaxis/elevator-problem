# ============================================================
#   C Cross-Platform Build System
# ============================================================

# Default Compiler (will be set based on platform)
CC = none

# Default Compiler Flags
CFLAGS = none

# Default Platform (will be detected)
PLATFORM = none

# Debug flag
DEBUG =

# ------------------------------------------------------------
# Linux-specific information
LINUX_CC = gcc
LINUX_CFLAGS = -Os -Wall -Wextra -Werror -pedantic
LINUX_LDFLAGS = 

# Windows-specific information
WINDOWS_CC = x86_64-w64-mingw32-gcc
WINDOWS_CFLAGS = -Os -c -Wall -Wextra -Werror -pedantic
WINDOWS_LDFLAGS = 

# ------------------------------------------------------------
# Project folders
SRC = ./src
BUILD_DIR = ./build

# ------------------------------------------------------------
# Detect platform based on make command arguments
ifneq (,$(findstring linux,$(MAKECMDGOALS)))
PLATFORM := linux
endif

ifneq (,$(findstring windows,$(MAKECMDGOALS)))
PLATFORM := windows
endif

# ------------------------------------------------------------
# Project source files
SRC_FILES = $(shell find $(SRC) -name '*.c')
OBJ_FILES = $(patsubst $(SRC)/%.c,$(BUILD_DIR)/%.o,$(SRC_FILES))

# ------------------------------------------------------------
# Output binary name
ifeq ($(PLATFORM), windows)
	CC = $(WINDOWS_CC)
	CFLAGS = $(WINDOWS_CFLAGS)
	LDFLAGS = $(WINDOWS_LDFLAGS)
	OUT = $(BUILD_DIR)/elevate.exe
else ifeq ($(PLATFORM), linux)
	CC = $(LINUX_CC)
	CFLAGS = $(LINUX_CFLAGS)
	LDFLAGS = $(LINUX_LDFLAGS)
	OUT = $(BUILD_DIR)/elevate
endif

# ------------------------------------------------------------
# Debug flag
ifneq (,$(findstring --debug,$(MAKECMDGOALS)))
	DEBUG = -g
	CFLAGS += $(DEBUG)
endif

# ------------------------------------------------------------
# Default target: Display usage help
default:
	@echo "Usage:"
	@echo "  make build linux|windows           - Build for your platform"
	@echo "  make run linux|windows             - Run the built program"
	@echo "  make build --debug linux|windows   - Build with debug symbols"
	@echo "  make run --debug linux|windows     - Run with debug symbols"
	@echo "  make clean                         - Clean the build directory"

# ------------------------------------------------------------
# Ensure build directories exist
check_dirs:
	@mkdir -p $(BUILD_DIR)

# ------------------------------------------------------------
$(BUILD_DIR)/%.o: $(SRC)/%.c | check_dirs
	@echo "Compiling $< -> $@"
	$(CC) $(CFLAGS) -c $< -o $@

# ------------------------------------------------------------
$(OUT): $(OBJ_FILES) | check_dirs
	@echo "Linking final executable: $(OUT)"
	$(CC) $(CFLAGS) $(OBJ_FILES) -o $(OUT) $(LDFLAGS)

# ------------------------------------------------------------
# Build target
build: $(OUT)

# ------------------------------------------------------------
# Run target
run: build
ifeq ($(PLATFORM), windows)
	@echo "Running application..."
	@start "" "$(OUT)"
else ifeq ($(PLATFORM), linux)
	@echo "Running application..."
	$(OUT)
else
	@echo "Specify a platform: make run linux or make run windows"
endif

# ------------------------------------------------------------
# Clean target
clean:
	@echo "Cleaning build directory..."
	rm -rf $(BUILD_DIR)
	@mkdir -p $(BUILD_DIR)

# ------------------------------------------------------------
# Declare linux/windows as fake targets so make doesn’t fail
.PHONY: linux windows
linux:
	@true
windows:
	@true
