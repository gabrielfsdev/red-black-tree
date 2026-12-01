CXX      := g++
CXXFLAGS := -std=c++11 -Wall -Wextra -O2
SRC_DIR  := src
OBJ_DIR  := build

SRC_DIRS := $(SRC_DIR) $(SRC_DIR)/rbtree $(SRC_DIR)/testes $(SRC_DIR)/experimentos
OBJ_DIRS := $(SRC_DIRS:$(SRC_DIR)%=$(OBJ_DIR)%)

ifeq ($(OS),Windows_NT)
  EXE := .exe
endif
TARGET := rbtree$(EXE)

SRCS := $(wildcard $(SRC_DIRS:%=%/*.cpp))
OBJS := $(SRCS:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

FONTES_FORMATAVEIS := $(SRCS) $(wildcard $(SRC_DIRS:%=%/*.hpp) include/*.hpp) $(wildcard include/interno/*.hpp)

.PHONY: all run test exp clean format format-check lint

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIRS)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(OBJ_DIRS):
	mkdir -p $@

run: $(TARGET)
	./$(TARGET)

test: $(TARGET)
	./$(TARGET) --testes

exp: $(TARGET)
	./$(TARGET) --experimentos

clean:
	rm -rf $(OBJ_DIR) $(TARGET)

format:
	clang-format -i $(FONTES_FORMATAVEIS)

format-check:
	clang-format --dry-run --Werror $(FONTES_FORMATAVEIS)

lint:
	clang-tidy $(SRCS) -- -std=c++11

-include $(DEPS)
