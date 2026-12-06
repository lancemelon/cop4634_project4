CXX      = g++
# -O0 keeps the compiler from reordering or removing the access loops
CXXFLAGS = -std=c++11 -Wall -Wextra -O0

all: matrix

matrix: matrix.cpp
	$(CXX) $(CXXFLAGS) -o matrix matrix.cpp

clean:
	rm -f matrix

.PHONY: all clean
