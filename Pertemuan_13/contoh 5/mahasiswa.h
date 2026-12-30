#ifndef MAHASISWA_H
#define MAHASISWA_H

#include <string>

struct Mahasiswa {
	std::string nim;
	std::string nama;
	double ipk;
};

void cetak(const Mahasiswa& m);
double rataIpk(const Mahasiswa* data, int n);
int cariNim(const Mahasiswa* data, int n, const std::string& nim);

#endif