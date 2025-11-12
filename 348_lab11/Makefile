#makefile for EECS 348 Lab 9

CXX = g++
CXXFLAGS = -std=c++11 -Wall
TARGET = 348_lab11
SRC = 348_lab11.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)