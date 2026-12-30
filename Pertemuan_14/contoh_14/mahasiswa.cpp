#include "mahasiswa.h"

void inisialisasi(Database& db, int kapasitas) {
    db.items = new Mahasiswa[kapasitas];
    db.jumlah = 0;
    db.kapasitas = kapasitas;
}

void bebaskan(Database& db) {
    delete[] db.items;
    db.items = nullptr;
    db.jumlah = 0;
    db.kapasitas = 0;
}

bool tambah(Database& db, const Mahasiswa& m) {
    if (db.jumlah >= db.kapasitas) {
        return false;
    }

    db.items[db.jumlah] = m;
    ++db.jumlah;
    return true;
}

int cari(const Database& db, const std::string& nim) {
    for (int i = 0; i < db.jumlah; ++i) {
        if (db.items[i].nim == nim) {
            return i;
        }
    }

    return -1;
}

bool ubah(Database& db, const std::string& nim, const Mahasiswa& baru) {
    int idx = cari(db, nim);

    if (idx == -1) {
        return false;
    }

    db.items[idx] = baru;
    return true;
}

bool hapus(Database& db, const std::string& nim) {
    int idx = cari(db, nim);

    if (idx == -1) {
        return false;
    }

    for (int i = idx; i < db.jumlah - 1; ++i) {
        db.items[i] = db.items[i + 1];
    }

    --db.jumlah;
    return true;
}

void urutIpk(Database& db) {
    for (int i = 0; i < db.jumlah; ++i) {
        int maks = i;

        for (int j = i + 1; j < db.jumlah; ++j) {
            if (db.items[j].ipk > db.items[maks].ipk) {
                maks = j;
            }
        }

        Mahasiswa sementara = db.items[i];
        db.items[i] = db.items[maks];
        db.items[maks] = sementara;
    }
}

double rataIpk(const Database& db) {
    double total = 0.0;

    for (int i = 0; i < db.jumlah; ++i) {
        total += db.items[i].ipk;
    }

    return db.jumlah == 0 ? 0.0 : total / db.jumlah;
}

double ipkTertinggi(const Database& db) {
    if (db.jumlah == 0) {
        return 0.0;
    }

    double maks = db.items[0].ipk;

    for (int i = 1; i < db.jumlah; ++i) {
        if (db.items[i].ipk > maks) {
            maks = db.items[i].ipk;
        }
    }

    return maks;
}

