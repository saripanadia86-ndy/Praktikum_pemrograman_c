CXX = g++
CXXFLAGS = -std=c++11 -Wall

app: main.o mahasiswa.o
	$(CXX) $(CXXFLAGS) main.o mahasiswa.o -o app

main.o: main.cpp mahasiswa.h
	$(CXX) $(CXXFLAGS) -c main.cpp

mahasiswa.o: mahasiswa.cpp mahasiswa.h
	$(CXX) $(CXXFLAGS) -c mahasiswa.cpp

clean:
	rm -f *.o app

.PHONY: clean
