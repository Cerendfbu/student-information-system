CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude
LDLIBS = -lpqxx -lpq
TARGET = sis
SOURCES = src/main.cpp src/Database.cpp src/Validation.cpp
HEADERS = $(wildcard include/*.h)

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET) $(LDLIBS)

clean:
	rm -f $(TARGET)

.PHONY: all clean