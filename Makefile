
LOG_LEVEL ?= 0

CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -g -DLOG_LEVEL=$(LOG_LEVEL)

TARGET = gameboy
SOURCES = gameboy.cpp cpu.cpp memory.cpp registers.cpp
OBJECTS = $(SOURCES:.cpp=.o)
HEADERS = cpu.h logger.h memory.h registers.h

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $(TARGET)

%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)
