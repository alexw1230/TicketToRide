CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -g -Iinclude

build/main: $(wildcard src/*.cpp include/*.h)
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(filter %.cpp,$^) -o $@

run: build/main
	./build/main

clean:
	rm -rf build

.PHONY: run clean