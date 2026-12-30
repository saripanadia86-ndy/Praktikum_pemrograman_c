#ifndef MAHASISWA_H
#define MAHASISWA_H

#include <string>

struct Mahasiswa {
    std::string nim;
    std::string nama;
    double ipk;
};

struct Database {
    Mahasiswa* items;
    int jumlah;
    int kapasitas;
};

void inisialisasi(Database& db, int kapasitas);
void bebaskan(Database& db);

bool tambah(Database& db, const Mahasiswa& m);
int cari(const Database& db, const std::string& nim);
bool ubah(Database& db, const std::string& nim, const Mahasiswa& baru);
bool hapus(Database& db, const std::string& nim);

void urutIpk(Database& db);
double rataIpk(const Database& db);
double ipkTertinggi(const Database& db);

#endif
