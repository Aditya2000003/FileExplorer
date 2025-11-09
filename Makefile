CXX = g++
CXXFLAGS = -Iinclude -std=c++17

SRC = src/main.cpp src/file_ops.cpp
TARGET = file_explorer

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)
