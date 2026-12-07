CXX      = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra
FONTES   = $(wildcard src/*.cpp)
BINARIO  = trab2

$(BINARIO): $(FONTES) $(wildcard src/*.h)
	$(CXX) $(CXXFLAGS) $(FONTES) -o $(BINARIO)

clean:
	rm -f $(BINARIO)

.PHONY: clean
