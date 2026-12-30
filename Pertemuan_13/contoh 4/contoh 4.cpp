#include <iostream>
#include "counter.h"
#include "counter.cpp"

int main() {
	tambah();
	tambah();
	tambah();
	std::cout << "Nilai counter: " << nilai() << '\n';
	
	reset();
	std::cout << "Setelah reset: " << nilai() << '\n';
	return 0;
}