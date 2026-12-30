#include <iostream>
#include "geometri.h"
#include "geometri.cpp"

int main() {
	double r = 5.0;
	std::cout << "Luas    : " << geometri::luasLingkaran(r) << '\n';
	std::cout << "Keliling: " << geometri::kelilingLingkaran(r) << '\n';
	std::cout << "Volume  : " << geometri::volumeBola(r) << '\n';
	return 0;
}