#Compiler
CXX = g++
CXXFLAGS = -Wall -std=c++17

#Output program name
TARGET = string_calculator

#Build rule
all: $(TARGET)

$(TARGET): main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o $(TARGET)

# Clean rule
clean:
	rm -f $(TARGET)
