#include <iostream>
#include "mahasiswa.h"
#include "mahasiswa.cpp"

int main() {
	Mahasiswa data[] = {
	     {"2026001", "Budi", 3.75},
	     {"2026002", "Siti", 3.90}
	};
	int n = sizeof(data) / sizeof(data[0]);
	
	for (int i = 0; i < n; ++i) cetak(data[i]);
	
	std::cout << "Rata-rata IPK: " << rataIpk(data, n) << '\n';
	std::cout << "Cari 2026002: indeks "
			  << cariNim(data, n, "2026002") << '\n';
	return 0;
		 
}