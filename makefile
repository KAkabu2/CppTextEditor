CXX = g++
CXXFLAGS = -Wall -std=c++17
LDFLAGS = -lole32 -lshlwapi
SOURCES = main.cpp editor/editor.cpp window/window.cpp
TARGET = main

all: $(TARGET)

$(TARGET): $(SOURCES)
    $(CXX) $(CXXFLAGS) $(SOURCES) $(LDFLAGS) -o $(TARGET)

clean:
    rm -f $(TARGET)