CC       = gcc
CXX      = g++
CFLAGS   = -Wall -Wextra -Werror -std=c11 -g -Iinclude
CXXFLAGS = -Wall -Wextra -Werror -std=c++17 -g -Iinclude
TESTLIBS = -lgtest -pthread
VALGRIND = valgrind --leak-check=full --show-leak-kinds=all --error-exitcode=1

BUILD = build
DEMO  = zero_matrix
TEST  = test_zero_matrix

.PHONY: all run test valgrind clean

all: $(DEMO) $(TEST)

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/matrix.o: src/matrix.c include/matrix.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/demo.o: demo/demo.c include/matrix.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/tests.o: tests/tests.cpp include/matrix.h | $(BUILD)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(DEMO): $(BUILD)/demo.o $(BUILD)/matrix.o
	$(CC) $(CFLAGS) $^ -o $@

# tests.cpp has its own main() (prints "All tests passed successfully."),
# so gtest_main is not linked.
$(TEST): $(BUILD)/tests.o $(BUILD)/matrix.o
	$(CXX) $(CXXFLAGS) $^ -o $@ $(TESTLIBS)

run: $(DEMO)
	./$(DEMO)

test: $(TEST)
	./$(TEST)

valgrind: $(DEMO) $(TEST)
	$(VALGRIND) ./$(DEMO)
	$(VALGRIND) ./$(TEST)

clean:
	rm -rf $(BUILD) $(DEMO) $(TEST)
