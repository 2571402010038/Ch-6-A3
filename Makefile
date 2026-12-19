CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Iinclude
SRC      := $(wildcard src/*.cpp)
LIB_SRC  := $(filter-out src/main.cpp,$(SRC))
HDR      := $(wildcard include/*.h)
TARGET   := baixe
TEST_BIN := kiemthu

all: $(TARGET)

$(TARGET): $(SRC) $(HDR)
	$(CXX) $(CXXFLAGS) $(SRC) -o $@

run: $(TARGET)
	./$(TARGET)

test: $(TEST_BIN)
	./$(TEST_BIN)

$(TEST_BIN): $(LIB_SRC) tests/test_main.cpp $(HDR)
	$(CXX) $(CXXFLAGS) $(LIB_SRC) tests/test_main.cpp -o $@

clean:
	rm -f $(TARGET) $(TARGET).exe $(TEST_BIN) $(TEST_BIN).exe

.PHONY: all run test clean
