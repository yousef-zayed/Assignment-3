CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -Iinclude -Wno-missing-field-initializers

TARGET = board_games

SRC = src/*

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)
