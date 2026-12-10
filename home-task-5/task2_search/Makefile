CC       = gcc
CXX      = g++
CFLAGS   = -Wall -Wextra -Werror -std=c11 -g -Iinclude
CXXFLAGS = -Wall -Wextra -Werror -std=c++17 -g -Iinclude
TESTLIBS = -lgtest -pthread
VALGRIND = valgrind --leak-check=full --show-leak-kinds=all --error-exitcode=1

BUILD = build
DEMO  = search
TEST  = test_search

.PHONY: all run test valgrind clean

all: $(DEMO) $(TEST)

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/search.o: src/search.c include/search.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/demo.o: demo/demo.c include/search.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/tests.o: tests/tests.cpp include/search.h | $(BUILD)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(DEMO): $(BUILD)/demo.o $(BUILD)/search.o
	$(CC) $(CFLAGS) $^ -o $@

# tests.cpp has its own main() (prints "All tests passed successfully."),
# so gtest_main is not linked.
$(TEST): $(BUILD)/tests.o $(BUILD)/search.o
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
