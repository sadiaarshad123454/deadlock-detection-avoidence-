CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude
SRC = src/main.cpp src/banker.cpp src/rag.cpp

deadlock: $(SRC) include/banker.h include/rag.h
	$(CXX) $(CXXFLAGS) -o deadlock $(SRC)

test: deadlock
	bash tests/run_tests.sh

demo: deadlock
	./deadlock demo

clean:
	rm -f deadlock
