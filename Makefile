CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -Iinclude -Wno-missing-field-initializers -Wno-unused-parameter

TARGET = board_games

SRC = src/main.cpp\
	src/inf-XO.cpp\
	src/numerical_tic_tac_toe.cpp\
	src/XO5.cpp\
	src/word_tic_tac_toe.cpp\
	src/obstacle_xo.cpp\
	src/memory_xo.cpp\
	src/misere.cpp\
	src/diamondXO.cpp\
	src/XO4.cpp\
	src/pyramid.cpp\
	src/Four-in-a-row.cpp\
	src/SU_Game.cpp

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)
