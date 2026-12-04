CXX = g++
CXXFLAGS = -std=c++23 -O2 -Wall -Wextra -Wshadow

DAY ?= 01
DIR = day$(DAY)

$(DIR)/main: $(DIR)/main.cpp
	@$(CXX) $(CXXFLAGS) $< -o $@

run: $(DIR)/main
	@time ./$(DIR)/main < $(DIR)/input.txt

test: $(DIR)/main
	@time ./$(DIR)/main < $(DIR)/sample.txt

.PHONY: run test