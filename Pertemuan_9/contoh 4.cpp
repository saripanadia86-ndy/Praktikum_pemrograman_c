#include <iostream>

int main() {
	int nilai = 10;
	int lain = 20;
	
	const int* pl = &nilai;
	std::cout << "*pl = " << *pl << '\n';
	pl = &lain;
	std::cout << "*pl setelah pindah = " << *pl << '\n';
	
	int* const p2 = &nilai;
	*p2 = 15;
	std::cout << "nilai setelah *p2 = 15: " << nilai << '\n';
	
	const int* const p3 = &nilai;
	std::cout << "p3* = " << *p3 << '\n';
	
	return 0;
}