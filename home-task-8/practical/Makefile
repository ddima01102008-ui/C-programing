CC       = gcc
CXX      = g++
CFLAGS   = -Wall -Wextra -Werror -std=c11 -g -Iinclude
CXXFLAGS = -Wall -Wextra -Werror -std=c++17 -g -Iinclude
TESTLIBS = -lgtest -pthread
VALGRIND = valgrind --leak-check=full --show-leak-kinds=all --error-exitcode=1

BUILD = build
DEMO  = c_vector
TEST  = test_c_vector

.PHONY: all run test valgrind clean

all: $(DEMO) $(TEST)

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/vector.o: src/vector.c include/vector.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/demo.o: demo/demo.c include/vector.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/tests.o: tests/tests.cpp include/vector.h | $(BUILD)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(DEMO): $(BUILD)/demo.o $(BUILD)/vector.o
	$(CC) $(CFLAGS) $^ -o $@

# tests.cpp has its own main() (prints "All tests passed successfully."),
# so gtest_main is not linked.
$(TEST): $(BUILD)/tests.o $(BUILD)/vector.o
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
