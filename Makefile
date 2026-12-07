CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
LDLIBS = -lpqxx -lpq
TARGET = sis
SOURCES = src/main.cpp

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET) $(LDLIBS)

clean:
	rm -f $(TARGET)

.PHONY: all clean