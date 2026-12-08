CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Werror -g -Iinclude
LDLIBS   = -lsfml-graphics -lsfml-window -lsfml-system

SRCS = $(wildcard src/*.cpp)
OBJS = $(SRCS:src/%.cpp=build/%.o)

all: main

main: $(OBJS)
	$(CXX) $(OBJS) -o $@ $(LDLIBS)

build/%.o: src/%.cpp | build
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

build:
	mkdir -p build

test: main
	./main --test

clean:
	rm -rf build main

.PHONY: all test clean

-include $(OBJS:.o=.d)
