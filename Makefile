CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude
LDLIBS = -lpqxx -lpq

TARGET = sis
SOURCES = src/main.cpp src/Database.cpp src/Validation.cpp
HEADERS = $(wildcard include/*.h)

BUILD_DIR = build
UNIT_TEST = $(BUILD_DIR)/validation_test
INTEGRATION_TEST = $(BUILD_DIR)/crud_test

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET) $(LDLIBS)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(UNIT_TEST): tests/validation_test.cpp src/Validation.cpp $(HEADERS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) tests/validation_test.cpp src/Validation.cpp -o $(UNIT_TEST)

$(INTEGRATION_TEST): tests/crud_test.cpp src/Database.cpp $(HEADERS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) tests/crud_test.cpp src/Database.cpp -o $(INTEGRATION_TEST) $(LDLIBS)

unit-test: $(UNIT_TEST)
	./$(UNIT_TEST)

integration-test: $(INTEGRATION_TEST)
	./$(INTEGRATION_TEST)

test: unit-test integration-test

clean:
	rm -f $(TARGET)
	rm -rf $(BUILD_DIR)

.PHONY: all unit-test integration-test test clean