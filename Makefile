# Makefile for Twelve Data WebSocket Client
# Alternative build system for those who prefer Make over CMake

CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++11
LDFLAGS = -lboost_system -lssl -lcrypto -lpthread

# Include directories (adjust paths as needed)
INCLUDES = -Ithird_party/websocketpp \
           -I/usr/include \
           -I/usr/local/include \
           -I/opt/homebrew/include

# Source files
SOURCES = main.cpp WebSocketClient.cpp Logger.cpp
OBJECTS = $(SOURCES:.cpp=.o)
TARGET = twelve_data_client

# Default target
all: $(TARGET)

# Build executable
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS) $(LDFLAGS)

# Compile source files to object files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Clean build artifacts
clean:
	rm -f $(OBJECTS) $(TARGET) *.log

# Install (optional)
install: $(TARGET)
	cp $(TARGET) /usr/local/bin/

# Phony targets
.PHONY: all clean install
