CC = gcc
CFLAGS = -Wall -Wextra -O2 -I./include
LDFLAGS = -lm -lgsl -lgslcblas -lcairo

SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = bin
OUTPUT_DIR = output

SRC = $(wildcard $(SRC_DIR)/*.c)
OBJ = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRC))
BIN = $(BIN_DIR)/lebesgue_integral_vis

# Create directories
DIRS = $(OBJ_DIR) $(BIN_DIR) $(OUTPUT_DIR)

.PHONY: all clean

all: $(DIRS) $(BIN)

$(DIRS):
	mkdir -p $@

$(BIN): $(OBJ) | $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR) $(OUTPUT_DIR)/*.png

run: all
	$(BIN)
	@echo "Done! Output image is in $(OUTPUT_DIR)"
