#include <iostream>
#include "stats.h"

int main() {
	int data[] = {70, 80, 90, 85, 75};
	int n = sizeof(data) / sizeof(data[0]);
	
	std::cout << "Rata-rata: " << rataRata(data, n) << '\n';
	std::cout << "Maksimum : " << maksimum(data, n) << '\n';
	std::cout << "Minimum  : " << minimum(data, n) << '\n';
	return 0;
}