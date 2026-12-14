
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

struct Tamu {
    std::string nama;
    std::string instansi;
    std::string pesan;
};

void tulisTamu(const Tamu& t, const std::string& berkas) {
    std::ofstream out(berkas, std::ios::app);

    if (!out.is_open()) {
        std::cout << "Gagal menulis berkas.\n";
        return;
    }

    out << t.nama << '|'
        << t.instansi << '|'
        << t.pesan << '\n';
}

void bacaTamu(const std::string& berkas) {
    std::ifstream in(berkas);

    if (!in.is_open()) {
        std::cout << "Belum ada data tamu.\n";
        return;
    }

    std::string baris;
    int nomor = 0;

    while (std::getline(in, baris)) {
        std::istringstream ss(baris);
        Tamu t;

        std::getline(ss, t.nama, '|');
        std::getline(ss, t.instansi, '|');
        std::getline(ss, t.pesan, '|');

        ++nomor;

        std::cout << nomor << ". "
                  << t.nama << " ("
                  << t.instansi << "): "
                  << t.pesan << '\n';
    }

    std::cout << "Total tamu: " << nomor << '\n';
}

int main() {
    Tamu t;

    std::cout << "Nama : ";
    std::getline(std::cin, t.nama);

    std::cout << "Instansi : ";
    std::getline(std::cin, t.instansi);

    std::cout << "Pesan : ";
    std::getline(std::cin, t.pesan);

    tulisTamu(t, "contoh_buku_tamu.txt");

    std::cout << "\nDaftar tamu:\n";

    bacaTamu("contoh_buku_tamu.txt");

    return 0;
}
