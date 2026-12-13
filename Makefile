# Простой Makefile для лабораторной работы № 4.
# Использование: make            - собрать всё
#                make test       - запустить тесты BigUInt и LLM
#                make bench0     - бенчмарк без оптимизации
#                make bench2     - бенчмарк с оптимизацией
#                make clean      - удалить build/

CC       = gcc
CXX      = g++
CFLAGS   = -std=c11 -Wall -Wextra -Wpedantic
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic
BUILD    = build

.PHONY: all test bench0 bench2 clean pointers arrays dynamic goto_cleanup \
        structs text_file binary_file pointer_trap new_delete raii fixed \
        linked bigint factorial model1 model2

all: pointers arrays dynamic goto_cleanup structs text_file binary_file \
     pointer_trap new_delete raii fixed linked bigint factorial model1 model2

$(BUILD):
	@mkdir -p $(BUILD)

# ---------- Указатели ----------

pointers: $(BUILD)/pointers
arrays: $(BUILD)/arrays
dynamic: $(BUILD)/dynamic
goto_cleanup: $(BUILD)/goto_cleanup

$(BUILD)/pointers: pointers/pointers.c | $(BUILD)
	$(CC) $(CFLAGS) $< -o $@

$(BUILD)/arrays: pointers/arrays.c | $(BUILD)
	$(CC) $(CFLAGS) $< -o $@

$(BUILD)/dynamic: pointers/dynamic.c | $(BUILD)
	$(CC) $(CFLAGS) $< -o $@

$(BUILD)/goto_cleanup: pointers/goto_cleanup.c | $(BUILD)
	$(CC) $(CFLAGS) $< -o $@

# ---------- Структуры и файлы ----------

structs: $(BUILD)/structs
text_file: $(BUILD)/text_file
binary_file: $(BUILD)/binary_file
pointer_trap: $(BUILD)/pointer_trap

$(BUILD)/structs: structs_files/structs.c | $(BUILD)
	$(CC) $(CFLAGS) $< -o $@

$(BUILD)/text_file: structs_files/text_file.c | $(BUILD)
	$(CC) $(CFLAGS) $< -o $@

$(BUILD)/binary_file: structs_files/binary_file.c | $(BUILD)
	$(CC) $(CFLAGS) $< -o $@

$(BUILD)/pointer_trap: structs_files/pointer_trap.c | $(BUILD)
	$(CC) $(CFLAGS) $< -o $@

# ---------- C++ ----------

new_delete: $(BUILD)/new_delete
raii: $(BUILD)/raii

$(BUILD)/new_delete: cpp_memory/new_delete.cpp | $(BUILD)
	$(CXX) $(CXXFLAGS) $< -o $@

$(BUILD)/raii: cpp_memory/raii.cpp | $(BUILD)
	$(CXX) $(CXXFLAGS) $< -o $@

# ---------- Фиксированная точка ----------

fixed: $(BUILD)/fixed_demo

$(BUILD)/fixed_demo: fixed/main.c fixed/fixed.c fixed/fixed.h | $(BUILD)
	$(CC) $(CFLAGS) fixed/main.c fixed/fixed.c -o $@

# ---------- Двусвязное число ----------

linked: $(BUILD)/linked_number

$(BUILD)/linked_number: linked_number/main.c linked_number/digit.c linked_number/digit.h | $(BUILD)
	$(CC) $(CFLAGS) linked_number/main.c linked_number/digit.c -o $@

# ---------- BigUInt ----------

bigint: $(BUILD)/bigint_demo
factorial: $(BUILD)/factorial

$(BUILD)/bigint_demo: bigint/main.c bigint/bigint.c bigint/bigint.h | $(BUILD)
	$(CC) $(CFLAGS) bigint/main.c bigint/bigint.c -o $@

$(BUILD)/factorial: bigint/factorial.c bigint/bigint.c bigint/bigint.h | $(BUILD)
	$(CC) $(CFLAGS) bigint/factorial.c bigint/bigint.c -o $@

# ---------- LLM ----------

model1: $(BUILD)/model_1
model2: $(BUILD)/model_2

$(BUILD)/model_1: llm/model_1.c | $(BUILD)
	$(CC) $(CFLAGS) $< -o $@

$(BUILD)/model_2: llm/model_2.c | $(BUILD)
	$(CC) $(CFLAGS) $< -o $@

# ---------- Тесты ----------

test: $(BUILD)/bigint_demo $(BUILD)/model_1 $(BUILD)/model_2
	@echo "=== bigint tests ==="
	./$(BUILD)/bigint_demo
	@echo
	@echo "=== LLM model 1 ==="
	./$(BUILD)/model_1
	@echo
	@echo "=== LLM model 2 ==="
	./$(BUILD)/model_2

# ---------- Бенчмарк ----------

bench0: | $(BUILD)
	$(CXX) $(CXXFLAGS) -O0 bigint/benchmark.cpp -o $(BUILD)/benchmark_O0
	./$(BUILD)/benchmark_O0

bench2: | $(BUILD)
	$(CXX) $(CXXFLAGS) -O2 bigint/benchmark.cpp -o $(BUILD)/benchmark_O2
	./$(BUILD)/benchmark_O2

clean:
	rm -rf $(BUILD)
