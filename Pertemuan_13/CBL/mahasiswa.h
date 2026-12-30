#ifndef MAHASISWA_H
#define MAHASISWA_H

#include <string>
#include <vector>

struct Mahasiswa {
	std::string nim;
	std::string nama;
	double ipk;
};

void inputMahasiswa(std::vector<Mahasiswa>&data);
void tampilMahasiswa(const std::vector<Mahasiswa>& data);
double rataRataIPK(const std::vector<Mahasiswa>& data);
void urutkanMahasiswa(std::vector<Mahasiswa>& data);
void cariMahasiswa(const std::vector<Mahasiswa>& data);

#endif