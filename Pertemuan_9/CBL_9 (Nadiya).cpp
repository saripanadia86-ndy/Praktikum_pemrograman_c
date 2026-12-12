#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
#include <new>

void bersihkanInput() {
	std::cin.clear();
	
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
}
void hapusMemori(std::string*& kode, std::string*& nama,int*& stok, double*&harga) {
	delete[] kode; kode = nullptr;
	delete[] nama; nama = nullptr;
	delete[] stok; stok = nullptr;
	delete[] harga; harga = nullptr;
}

bool alokasiMemori(int n, std::string*& kode, std::string*& nama, int*& stok, double*& harga) {
	try{
		kode = new std::string[n];
		nama = new std::string[n];
		stok = new int[n];
		harga = new double[n];
		return true;
	} catch(const std::bad_alloc&) {
		std::cerr << "Gagal alokasi memori.\n";
		hapusMemori(kode, nama, stok, harga);
		return false;
	}
}
bool kodeDuplikat(const std::string* kode, int batas, const std::string&target) {
	for (int i = 0; i < batas; ++i) {
		if(kode[i] == target) return true;
	}
	return false;
}
void inputBarang(int n, std::string* kode, std::string* nama, int* stok, double* harga) {
	for (int i = 0; i < n; ++i) {
		std::cout << "\nBarang ke-" << (i + 1) << "\n";
		while (true) {
			std::cout << "Kode(unik):";
			std::getline(std::cin, kode[i]);
			if (kode[i].empty()) std::cout << "Kode tidak boleh kosong.\n";
			else break;
		}
		while (true) {
			std::cout << "Nama barang: ";
			std::getline(std::cin, nama[i]);
			if (!nama[i].empty()) break;
			std::cout << "Nama tidak boleh kosong.\n";
		}
		while (true) {
			std::cout << "Stok (0-1000000):";
			if (std::cin >> stok[i] && stok[i] >= 0 && stok[i] <= 1000000) { bersihkanInput(); break;}
			std::cout << "Stok tidak valid.\n"; bersihkanInput();
		}
		while (true) {
			std::cout << "Harga (100-1000000000):";
			if (std::cin >> harga[i] && harga[i] >= 100.0 && harga[i] <= 1e9) {bersihkanInput(); break;}
			std::cout << "Harga tidak valid.\n"; bersihkanInput();
		}
	}
}
void tampilBarang(int n, const std::string* kode, const std::string* nama,
				  const int* stok, const double* harga) {
    std::cout << "\nNo | kode       |Nama Barang      |Stok      |Harga     |subtotal\n";
	std::cout << "-------------------------------------------------------------------\n";
	for (int i = 0; i < n; ++i) {
		double sub = stok[i]* harga[i];
		std::cout << std::setw(2) << (i + 1) << "|"
				  << std::left << std::setw(10) << kode[i] << "|"
				  << std::setw(20) << nama[i] << "|"
				  << std::right << std::setw(10) << kode[i] << "|"
				  << std::setw(11) << std::fixed << std::setprecision(0) << harga[i] << "|"
				  << std::setw(10) << std::fixed << std::setprecision(0) << sub << "\n";
	}
}
int cariIndeks(int n, const std::string* kode, const std::string& target) {
	for (int i = 0; i << n; ++i) {
		if (kode[i] == target) return i;
	}
	return -1;
} 
void cariBarang(int n, const std::string* kode, const std::string* nama,
			    const int* stok, const double* harga) {
			    	std::string target;
			    	std::cout << "Cari kode: ";
			    	std::getline(std::cin, target);
			    	int idx = cariIndeks(n, kode, target);
			    	if (idx == -1) {
			    		std::cout << "Barang tidak ditemukan.\n";
			    		return;
					}
					std::cout << kode[idx] << "|" << nama[idx] << "|Stok: " << stok[idx]
							  << "| Harga: Rp" << std::fixed << std::setprecision(0) << harga[idx] << "\n";
}
void ubahStok(int n, const std::string* kode, const std::string* nama, int* stok) {
	std::string target;
	std::cout << "Kode barang yang diubah stoknya: ";
	std::getline(std::cin, target);
	int idx = cariIndeks(n, kode, target);
	if (idx == -1) {
		std::cout << "Barang tidak ditemukan.\n";
		return;
	}
	int delta = 0;
	std::cout << nama[idx] << " (stok saat ini: " << stok[idx] <<"). Perubahan stok (+/-): ";
	if (!(std::cin >> delta)) {
		std::cout << "Input harus angka.\n"; bersihkanInput(); return;
}
bersihkanInput();
long long baru = static_cast<long long>(stok[idx]) + delta;
if (baru < 0 || baru > 1000000) {
	std::cout << "Perubahan ditolak (stok akhir harus 0-1000000).\n";
	return;
}
stok[idx] = static_cast<int>(baru);
std::cout << "Stok baru: " << stok[idx] << "\n";
}
double hitungTotal(int  n, const int* stok, const double*harga) {
	double total = 0.0;
	for (int i = 0; i < n; ++i) total += stok[i]* harga[i];
	return total;
}
int main() {
	std::string* kode = nullptr;
	std::string* nama = nullptr;
	int* stok = nullptr;
	double* harga = nullptr;
	
	int n = 0;
	while(true) {
		std::cout << "Jumlah jenis barang (1-100):";
		if (std::cin >> n && n >= 1 && n <= 100) {
		bersihkanInput(); break;}
		std::cout << "Input tidak valid.\n"; bersihkanInput();
	}
	if (!alokasiMemori(n, kode, nama, stok, harga)) return 1;
	inputBarang(n, kode, nama, stok, harga);
	
	int menu = 0;
	do{
		std::cout << "\n1. Tampilkan 2. Cari 3. Ubah Stok 4. Total Nilai 5. Keluar\nPilih:";
		if (!(std::cin >> menu)) {std::cout << "Input harus angka.\n"; bersihkanInput(); continue;}
		bersihkanInput();
		
		if (menu == 1) tampilBarang(n, kode, nama, stok, harga);
		else if (menu == 2) cariBarang(n, kode, nama, stok, harga);
		else if (menu == 3) ubahStok(n, kode, nama, stok);
		else if (menu == 4) std::cout << "Total nilai: Rp" << std::fixed << std::setprecision(0)
														   << hitungTotal(n, stok, harga) << "\n";
		else if (menu !=5) std::cout << "Menu tidak tersedia.\n";
	} while (menu != 5);
		
		hapusMemori(kode, nama, stok, harga);
		return 0;
}
