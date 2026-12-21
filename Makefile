CXX = g++
CXXFLAGS = -Wall -Wextra -Wpedantic -std=c++17 
TARGET = app

SRC = $(wildcard *.cpp)
OBJ = $(SRC:.cpp=.o)

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(DEP) $(TARGET)

rebuild: clean $(TARGET)

.PHONY: clean rebuild