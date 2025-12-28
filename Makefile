
CXX = g++
CXXFLAGS = -Wall -g

TARGET = gameboy
SOURCES = gameboy.cpp cpu.cpp
OBJECTS = $(SOURCES:.cpp=.o)
HEADERS = cpu.hpp

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $(TARGET)

%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)
