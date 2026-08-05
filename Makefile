CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra
SRC = main.cpp lexer.cpp dfa.cpp
TARGET = lexer

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)
