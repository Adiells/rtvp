CXX ?= g++
CXXFLAGS ?= -O3 -std=c++17

SOURCES = construcao.cpp dataStruct.cpp localSearch.cpp perturbacao.cpp

.PHONY: all clean

all: main benchmark

main: main.cpp $(SOURCES) Data.h construcao.h dataStruct.h localSearch.h perturbacao.h
	$(CXX) $(CXXFLAGS) main.cpp $(SOURCES) -o main

benchmark: benchmark.cpp $(SOURCES) Data.h construcao.h dataStruct.h localSearch.h perturbacao.h
	$(CXX) $(CXXFLAGS) benchmark.cpp $(SOURCES) -o benchmark

clean:
	rm -f main benchmark