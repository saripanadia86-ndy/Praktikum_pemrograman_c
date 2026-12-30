#include "util.h"
#include <iostream>

void sapa(const std::string& nama) {
	std::cout << "Halo, " << nama << "!\n";
}

int panjang(const std::string& teks) {
	return static_cast<int>(teks.size());
}