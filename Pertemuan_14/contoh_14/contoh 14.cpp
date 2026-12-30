 #include <iomanip>
#include <iostream>
#include <limits>
#include <string>

#include "fileio.h"
#include "mahasiswa.h"

const char* BERKAS_DATA = "data_mahasiswa.txt";

void cetakGaris(int panjang, char karakter = '-') {
    for (int i = 0; i < panjang; ++i) {
        std::cout << karakter;
    }

    std::cout << '\n';
}

int bacaBilangan(const std::string& label, int minimum, int maksimum) {
    int nilai;

    while (true) {
        std::cout << label << " (" << minimum << "-" << maksimum << "): ";

        if (std::cin >> nilai && nilai >= minimum && nilai <= maksimum) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return nilai;
        }

        std::cout << "   ! Masukan tidak sah.\n";

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

double bacaIpk() {
    double ipk;

    while (true) {
        std::cout << "IPK (0-4): ";

        if (std::cin >> ipk && ipk >= 0.0 && ipk <= 4.0) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return ipk;
        }

        std::cout << "      ! IPK harus 0 sampai 4.\n";

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

bool fieldValid(const std::string& teks) {
    return !teks.empty() &&
           teks.find('|') == std::string::npos;
}

std::string bacaField(const std::string& label) {
    std::string nilai;

    while (true) {
        std::cout << label << ": ";
        std::getline(std::cin, nilai);

        if (fieldValid(nilai)) {
            return nilai;
        }

        std::cout << "      ! Tidak boleh kosong/mengandung '|'.\n";
    }
}

void tampil(const Database& db) {
    if (db.jumlah == 0) {
        std::cout << "Belum ada data.\n";
        return;
    }

    cetakGaris(50, '=');

    std::cout << std::left << std::setw(12) << "NIM"
              << std::setw(24) << "Nama"
              << std::right << std::setw(8) << "IPK" << '\n';

    cetakGaris(50, '=');

    for (int i = 0; i < db.jumlah; ++i) {
        std::cout << std::left << std::setw(12) << db.items[i].nim
                  << std::setw(24) << db.items[i].nama
                  << std::right << std::setw(8) << db.items[i].ipk
                  << '\n';
    }

    cetakGaris(50, '=');
}

int main() {
    Database db;

    inisialisasi(db, 1000);

    if (!muat(db, BERKAS_DATA)) {
        std::cout << "Belum ada berkas data; memulai database kosong.\n";
    }

    int pilihan;

    do {
        std::cout << "\n";

        cetakGaris(42, '=');
        std::cout << "     SIAKAD MINI - DATA MAHASISWA\n";
        cetakGaris(42, '=');

        std::cout << "1. Tambah mahasiswa\n";
        std::cout << "2. Tampilkan semua\n";
        std::cout << "3. Cari berdasarkan NIM\n";
        std::cout << "4. Ubah data\n";
        std::cout << "5. Hapus data\n";
        std::cout << "6. Urutkan berdasarkan IPK\n";
        std::cout << "7. Statistik\n";
        std::cout << "8. Simpan\n";
        std::cout << "9. Keluar\n";

        pilihan = bacaBilangan("Pilihan", 1, 9);

        switch (pilihan) {

            case 1: {
                Mahasiswa m;

                m.nim = bacaField("NIM");

                if (cari(db, m.nim) != -1) {
                    std::cout << "NIM sudah ada.\n";
                    break;
                }

                m.nama = bacaField("Nama");
                m.ipk = bacaIpk();

                if (tambah(db, m)) {
                    simpan(db, BERKAS_DATA);
                    std::cout << "Data ditambahkan.\n";
                } else {
                    std::cout << "Kapasitas penuh.\n";
                }

                break;
            }

            case 2:
                tampil(db);
                break;

            case 3: {
                std::string nim = bacaField("NIM");
                int idx = cari(db, nim);

                if (idx == -1) {
                    std::cout << "Tidak ditemukan.\n";
                } else {
                    std::cout << "Nama: " << db.items[idx].nama
                              << ", IPK: " << db.items[idx].ipk << '\n';
                }

                break;
            }

            case 4: {
                std::string nim = bacaField("NIM");
                int idx = cari(db, nim);

                if (idx == -1) {
                    std::cout << "Tidak ditemukan.\n";
                    break;
                }

                Mahasiswa baru;

                baru.nim = nim;
                baru.nama = bacaField("Nama baru");
                baru.ipk = bacaIpk();

                ubah(db, nim, baru);
                simpan(db, BERKAS_DATA);

                std::cout << "Data diubah.\n";
                break;
            }

            case 5: {
                std::string nim = bacaField("NIM");

                if (hapus(db, nim)) {
                    simpan(db, BERKAS_DATA);
                    std::cout << "Data dihapus.\n";
                } else {
                    std::cout << "Tidak ditemukan.\n";
                }

                break;
            }

            case 6:
                urutIpk(db);
                simpan(db, BERKAS_DATA);

                std::cout << "Data diurutkan berdasarkan IPK.\n";
                tampil(db);
                break;

            case 7:
                std::cout << std::fixed << std::setprecision(2);

                std::cout << "Jumlah mahasiswa : " << db.jumlah << '\n';
                std::cout << "Rata-rata IPK    : " << rataIpk(db) << '\n';
                std::cout << "IPK tertinggi    : " << ipkTertinggi(db) << '\n';

                break;

            case 8:
                if (simpan(db, BERKAS_DATA)) {
                    std::cout << "Data disimpan.\n";
                } else {
                    std::cout << "Gagal menyimpan.\n";
                }

                break;

            case 9:
                simpan(db, BERKAS_DATA);
                std::cout << "Program selesai.\n";
                break;
        }

    } while (pilihan != 9);

    bebaskan(db);

    return 0;
}
