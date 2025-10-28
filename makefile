CXX = g++
CXXFLAGS = -Wall -std=c++17

TARGET = Lab10_StringCalculator

all: $(TARGET)

$(TARGET): Lab10_StringCalculator.cpp
	$(CXX) $(CXXFLAGS) -o $(TARGET) Lab10_StringCalculator.cpp

clean:
	rm -f $(TARGET)
