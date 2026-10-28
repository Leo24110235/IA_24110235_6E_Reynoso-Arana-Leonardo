CXX = g++
CXXFLAGS = -std=c++17 -Wall -finput-charset=UTF-8 -fexec-charset=UTF-8 -I.
LDFLAGS = -lsfml-graphics -lsfml-window -lsfml-system

SRC = src/main.cpp
TARGET = arbol_semantico

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

run: all
	./$(TARGET)

makerun: all
	./$(TARGET)

clean:
	rm -f $(TARGET)
