CXX = g++
CXXFLAGS = -O3 -std=c++14 -Wall -Wextra -Werror -pedantic -pthread

a.out: main.cpp prime.cpp prime.h
	$(CXX) $(CXXFLAGS) main.cpp prime.cpp -o $@

clean:
	$(RM) a.out

.PHONY: clean
