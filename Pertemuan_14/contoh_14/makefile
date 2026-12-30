CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Iinclude

TARGET   := bin/siakad
OBJS     := src/main.o src/mahasiswa.o src/fileio.o

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) -o $@ $^

src/%.o: src/%.cpp include/mahasiswa.h include/fileio.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f src/*.o $(TARGET)

.PHONY: all clean
