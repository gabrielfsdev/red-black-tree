CXX      := g++
CXXFLAGS := -std=c++11 -Wall -Wextra -O2
SRC_DIR  := src
OBJ_DIR  := build
TARGET   := rbtree

SRCS := $(wildcard $(SRC_DIR)/*.cpp)
OBJS := $(SRCS:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

FONTES_FORMATAVEIS := $(wildcard $(SRC_DIR)/*.cpp include/*.hpp)

.PHONY: all run clean format format-check lint

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(OBJ_DIR):
	mkdir -p $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(OBJ_DIR) $(TARGET)

format:
	clang-format -i $(FONTES_FORMATAVEIS)

format-check:
	clang-format --dry-run --Werror $(FONTES_FORMATAVEIS)

lint:
	clang-tidy $(SRCS) -- -std=c++11

-include $(DEPS)
