#include <iostream>
#include "matematika.h"

int main() {
	int a = 6, b = 7;
	std::cout << a << " + " << b << " = " << tambah(a, b) << '\n';
	std::cout << a << " * " << b << " = " << kali(a, b) << '\n';
	return 0;
}