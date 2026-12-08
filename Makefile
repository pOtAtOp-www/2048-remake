CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -g -Iinclude
TARGET   := build/game
SOURCES  := $(wildcard src/*.cpp)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES) | build
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

build:
	mkdir -p build

clean:
	rm -f $(TARGET)
