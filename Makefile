# Directories
SRC_DIR   = src
BUILD_DIR = build

# Compilers
CC_MAC = cc
CC_WIN = x86_64-w64-mingw32-gcc   # brew install mingw-w64
CC_LIN = x86_64-linux-gnu-gcc     # or run natively on Linux

# Sources and per-platform object lists
SRCS     = $(wildcard $(SRC_DIR)/*.c)
OBJS_MAC = $(SRCS:$(SRC_DIR)/%.c=$(BUILD_DIR)/mac/%.o)
OBJS_WIN = $(SRCS:$(SRC_DIR)/%.c=$(BUILD_DIR)/win/%.o)
OBJS_LIN = $(SRCS:$(SRC_DIR)/%.c=$(BUILD_DIR)/lin/%.o)

# macOS: system Raylib via pkg-config (brew install raylib)
CFLAGS_MAC  = -Wall -Wextra -I$(SRC_DIR) $(shell pkg-config --cflags raylib) $(EXTRA_CFLAGS)
LDFLAGS_MAC = $(shell pkg-config --libs raylib) \
              -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo

# Windows: set RAYLIB_WIN to your mingw Raylib prefix if needed
RAYLIB_WIN  ?= /usr/local/opt/mingw-w64
CFLAGS_WIN   = -Wall -Wextra -I$(SRC_DIR) -I$(RAYLIB_WIN)/include $(EXTRA_CFLAGS)
LDFLAGS_WIN  = -L$(RAYLIB_WIN)/lib -lraylib -lopengl32 -lgdi32 -lwinmm -static

# Linux: set RAYLIB_LIN to your cross-compiled Raylib prefix if needed
RAYLIB_LIN  ?= /usr
CFLAGS_LIN   = -Wall -Wextra -I$(SRC_DIR) -I$(RAYLIB_LIN)/include $(EXTRA_CFLAGS)
LDFLAGS_LIN  = -L$(RAYLIB_LIN)/lib -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

BIN_NAME = func-space-invaders
# Output binaries
TARGET_MAC = $(BUILD_DIR)/$(BIN_NAME)-mac
TARGET_WIN = $(BUILD_DIR)/$(BIN_NAME).exe
TARGET_LIN = $(BUILD_DIR)/$(BIN_NAME)-lin

.PHONY: all mac win lin debug run clean

all: mac

# ── macOS ─────────────────────────────────────────────────────────────────────
mac: $(BUILD_DIR)/mac $(TARGET_MAC)

$(TARGET_MAC): $(OBJS_MAC)
	$(CC_MAC) $^ -o $@ $(LDFLAGS_MAC)

$(BUILD_DIR)/mac/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)/mac
	$(CC_MAC) $(CFLAGS_MAC) -c $< -o $@

$(BUILD_DIR)/mac:
	mkdir -p $@

# ── Windows (cross-compile from macOS/Linux) ──────────────────────────────────
win: $(BUILD_DIR)/win $(TARGET_WIN)

$(TARGET_WIN): $(OBJS_WIN)
	$(CC_WIN) $^ -o $@ $(LDFLAGS_WIN)

$(BUILD_DIR)/win/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)/win
	$(CC_WIN) $(CFLAGS_WIN) -c $< -o $@

$(BUILD_DIR)/win:
	mkdir -p $@

# ── Linux (cross-compile or run natively on Linux) ───────────────────────────
lin: $(BUILD_DIR)/lin $(TARGET_LIN)

$(TARGET_LIN): $(OBJS_LIN)
	$(CC_LIN) $^ -o $@ $(LDFLAGS_LIN)

$(BUILD_DIR)/lin/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)/lin
	$(CC_LIN) $(CFLAGS_LIN) -c $< -o $@

$(BUILD_DIR)/lin:
	mkdir -p $@

# ── Debug (macOS, unoptimised) ────────────────────────────────────────────────
debug: EXTRA_CFLAGS = -O0 -g -DDEBUG
debug: clean mac

# ── Run ───────────────────────────────────────────────────────────────────────
run: mac
	./$(TARGET_MAC)

# ── Clean ─────────────────────────────────────────────────────────────────────
clean:
	rm -rf $(BUILD_DIR)
