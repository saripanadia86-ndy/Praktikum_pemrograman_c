#include <iostream>
#include <iomanip>
#include <string>

int main() {
	const int JUMLAH_KATEGORI = 3;
	char daftarKode[JUMLAH_KATEGORI] = {'A', 'D', 'L'};
	std::string daftarKategori[JUMLAH_KATEGORI] = {"Anak", "Dewasa", "Lansia"};
	long long daftarHarga[JUMLAH_KATEGORI] = {25000, 50000, 35000};
	
	char kode;
	int jumlah;
	int hari;
	std::cin >> kode >> jumlah >> hari;
	
	int idx = -1;
	for (int i = 0; i < JUMLAH_KATEGORI; ++i) {
		if (kode == daftarKode[i]) {
			idx = i;
			break;
		}
	} 
	
	long long harga = (idx != -1) ? daftarHarga[idx] : 0;
	std::string kategori = (idx != -1) ? daftarKategori[idx] : "Tidak Valid";
	
	double subtotal = static_cast<double>(harga) * jumlah;
	double diskon = (hari >= 1 && hari <= 4) ? subtotal * 0.10 : 0.0;
	double total = subtotal - diskon;
	
	std::cout << "Kategori : " << kategori << '\n';
	std::cout << "Harga    : " << harga << '\n';
	std::cout << "Jumlah   : " << jumlah << '\n'; 
	std::cout << std::fixed << std::setprecision(2);
	std::cout << "Subtotal : " << subtotal << '\n';
	std::cout << "Diskon   : " << diskon << '\n';
	std::cout << "Total    : " << total << '\n';
	
	return 0;
}