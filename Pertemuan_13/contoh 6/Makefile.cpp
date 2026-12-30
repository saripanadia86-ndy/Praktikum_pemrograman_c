CXX     := g++
CXXFLAGS:= -std=c++17 -Wall -Wextra

app:main.o stats.o
	$(CXX) $(CXXFLAGS) $^ -O app
	
main.o: main.cpp stats.h
	$(CXX) $(CXXFLAGS) -c main.cpp
	
stats.o: stats.cpp stats.h
	$(CXX) $(CXXFLAGS) -c stats.cpp
	
clean:
	rm -f *.o app
	
.PHONY: clean