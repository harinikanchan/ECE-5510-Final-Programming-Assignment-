CC = gcc
CFLAGS = -Wall -O3 -fopenmp -std=c11
LDFLAGS = -fopenmp

SRC_DIR = src
INC_DIR = include
OBJ_DIR = obj
BIN_DIR = .

SOURCES = $(SRC_DIR)/main.c $(SRC_DIR)/stack_seq.c $(SRC_DIR)/stack_lock.c $(SRC_DIR)/stack_lockfree.c
OBJECTS = $(SOURCES:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
TARGET = $(BIN_DIR)/benchmark

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJECTS) | $(BIN_DIR)
	$(CC) $(LDFLAGS) -o $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -I$(INC_DIR) -c -o $@ $<

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

clean:
	rm -rf $(OBJ_DIR) $(TARGET) results/data.csv

# Quick test to verify everything compiles and runs
test: $(TARGET)
	@echo "Running quick test..."
	./$(TARGET) seq 1 10000
	./$(TARGET) lock 2 10000
	./$(TARGET) lockfree 2 10000
	@echo "Test completed successfully!"

# Run full benchmarks
run: $(TARGET)
	@echo "Running benchmarks... (this may take a few minutes)"
	bash benchtest/bench_run.sh
