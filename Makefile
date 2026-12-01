CXX      := g++
CXXFLAGS := -std=c++11 -Wall -Wextra -O2
SRC_DIR  := src
OBJ_DIR  := build
TARGET   := rbtree

SRCS := $(shell find $(SRC_DIR) -name '*.cpp')
OBJS := $(SRCS:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

FONTES_FORMATAVEIS := $(SRCS) $(shell find $(SRC_DIR) include -name '*.hpp')

.PHONY: all run clean format format-check lint

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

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
