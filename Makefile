CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET = sorting_test
SOURCES = sorting.cpp test_sorting.cpp
OBJECTS = $(SOURCES:.cpp=.o)
HEADER = sorting.h

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

%.o: %.cpp $(HEADER)
	$(CXX) $(CXXFLAGS) -c $<

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: all run clean
