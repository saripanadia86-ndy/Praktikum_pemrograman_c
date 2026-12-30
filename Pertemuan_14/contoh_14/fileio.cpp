#include "fileio.h"
#include <fstream>
#include <sstream>

bool muat(Database& db, const std::string& path) {
    std::ifstream in(path);

    if (!in.is_open()) {
        return false;  // berkas belum ada: bukan error fatal
    }

    std::string baris;

    while (std::getline(in, baris)) {
        if (baris.empty()) continue;

        std::istringstream ss(baris);
        std::string nim, nama, ipk;

        std::getline(ss, nim, '|');
        std::getline(ss, nama, '|');
        std::getline(ss, ipk, '|');

        if (nim.empty() || nama.empty() || ipk.empty()) continue;

        try {
            Mahasiswa m{nim, nama, std::stod(ipk)};
            tambah(db, m);
        } catch (const std::exception&) {
            // lewati baris rusak
        }
    }

    return true;
}

bool simpan(const Database& db, const std::string& path) {
    std::ofstream out(path, std::ios::trunc);

    if (!out.is_open()) {
        return false;
    }

    for (int i = 0; i < db.jumlah; ++i) {
        out << db.items[i].nim << '|'
            << db.items[i].nama << '|'
            << db.items[i].ipk << '\n';
    }

    return true;
}
