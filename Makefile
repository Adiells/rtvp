CXX ?= g++
CXXFLAGS ?= -O3 -std=c++17

SRC_DIR := src
BIN_DIR := bin

SOURCES := $(SRC_DIR)/construcao.cpp $(SRC_DIR)/dataStruct.cpp $(SRC_DIR)/localSearch.cpp $(SRC_DIR)/perturbacao.cpp
HEADERS := $(SRC_DIR)/Data.h $(SRC_DIR)/construcao.h $(SRC_DIR)/dataStruct.h $(SRC_DIR)/localSearch.h $(SRC_DIR)/perturbacao.h

.PHONY: all clean

all: $(BIN_DIR)/main $(BIN_DIR)/benchmark

$(BIN_DIR)/main: $(SRC_DIR)/main.cpp $(SOURCES) $(HEADERS)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(SRC_DIR)/main.cpp $(SOURCES) -o $@

$(BIN_DIR)/benchmark: $(SRC_DIR)/benchmark.cpp $(SOURCES) $(HEADERS)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(SRC_DIR)/benchmark.cpp $(SOURCES) -o $@

clean:
	rm -rf $(BIN_DIR)
