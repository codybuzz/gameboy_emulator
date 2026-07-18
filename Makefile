
CXX = g++
CXXFLAGS = -Wall -g

TARGET = gameboy
SOURCES = gameboy.cpp cpu.cpp memory.cpp
OBJECTS = $(SOURCES:.cpp=.o)
HEADERS = cpu.h memory.h

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $(TARGET)

%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)
