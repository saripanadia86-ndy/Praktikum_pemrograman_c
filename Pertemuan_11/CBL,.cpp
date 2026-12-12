
#include <iostream>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

// Kapasitas maksimal array buku
const int MAX_BUKU = 100;

// ==========================================
// 1. DEFINISI STRUCT DAN ALIAS TIPE DATA
// ==========================================
struct Buku {
    string kode;
    string judul;
    string penulis;
    int tahun;
    int stok;
};

typedef Buku DaftarBuku[MAX_BUKU];
using Indeks = int;
using Jumlah = int;

// ==========================================
// 2. DEKLARASI FUNGSI (PROTOTIPE)
// ==========================================
void bersihkanBuffer();
bool isKosongAtauSpasi(const string& teks);
string inputStringValid(const string& prompt);
int inputAngkaValid(const string& prompt, int minVal, int maxVal);

Indeks cariIndeksBuku(
    const DaftarBuku daftar,
    Jumlah n,
    const string& kodeCari
);

void tampilkanMenu();
void tambahBuku(DaftarBuku daftar, Jumlah& n);
void tampilkanSemuaBuku(const DaftarBuku daftar, Jumlah n);
void cariBuku(const DaftarBuku daftar, Jumlah n);
void pinjamBuku(DaftarBuku daftar, Jumlah n);
void kembalikanBuku(DaftarBuku daftar, Jumlah n);
void urutkanBukuTahun(DaftarBuku daftar, Jumlah n);
void hapusBuku(DaftarBuku daftar, Jumlah& n);

// ==========================================
// 3. FUNGSI UTAMA
// ==========================================
int main() {
    DaftarBuku perpustakaan;
    Jumlah jumlahBuku = 0;
    int pilihan;

    do {
        tampilkanMenu();

        pilihan = inputAngkaValid(
            "Pilih menu (0-7): ", 0, 7
        );

        cout << "\n";

        switch (pilihan) {
            case 1:
                tambahBuku(perpustakaan, jumlahBuku);
                break;

            case 2:
                tampilkanSemuaBuku(perpustakaan, jumlahBuku);
                break;

            case 3:
                cariBuku(perpustakaan, jumlahBuku);
                break;

            case 4:
                pinjamBuku(perpustakaan, jumlahBuku);
                break;

            case 5:
                kembalikanBuku(perpustakaan, jumlahBuku);
                break;

            case 6:
                urutkanBukuTahun(perpustakaan, jumlahBuku);
                break;

            case 7:
                hapusBuku(perpustakaan, jumlahBuku);
                break;

            case 0:
                cout << "Terima kasih telah menggunakan "
                     << "Sistem Manajemen Perpustakaan.\n";
                break;
        }

    } while (pilihan != 0);

    return 0;
}

// ==========================================
// 4. FUNGSI BANTU DAN VALIDASI INPUT
// ==========================================

void bersihkanBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool isKosongAtauSpasi(const string& teks) {
    for (char c : teks) {
        if (c != ' ' && c != '\t') {
            return false;
        }
    }

    return true;
}

string inputStringValid(const string& prompt) {
    string input;

    while (true) {
        cout << prompt;
        getline(cin, input);

        if (!isKosongAtauSpasi(input)) {
            return input;
        }

        cout << "[Error] Input tidak boleh kosong! "
             << "Silakan coba lagi.\n";
    }
}

int inputAngkaValid(
    const string& prompt,
    int minVal,
    int maxVal
) {
    int nilai;

    while (true) {
        cout << prompt;

        if (cin >> nilai) {
            bersihkanBuffer();

            if (nilai >= minVal && nilai <= maxVal) {
                return nilai;
            }

            cout << "[Error] Nilai harus berada di rentang "
                 << minVal << " - " << maxVal << "!\n";

        } else {
            bersihkanBuffer();

            cout << "[Error] Input harus berupa angka!\n";
        }
    }
}

// ==========================================
// 5. FUNGSI PENCARIAN INDEKS BUKU
// ==========================================

Indeks cariIndeksBuku(
    const DaftarBuku daftar,
    Jumlah n,
    const string& kodeCari
) {
    for (Indeks i = 0; i < n; i++) {
        if (daftar[i].kode == kodeCari) {
            return i;
        }
    }

    return -1;
}

// ==========================================
// 6. FUNGSI TAMPILAN MENU
// ==========================================

void tampilkanMenu() {
    cout << "\n=============================================\n";
    cout << "       SISTEM MANAJEMEN PERPUSTAKAAN         \n";
    cout << "=============================================\n";

    cout << "1. Tambah Data Buku\n";
    cout << "2. Tampilkan Semua Buku\n";
    cout << "3. Cari Buku (berdasarkan Kode)\n";
    cout << "4. Pinjam Buku\n";
    cout << "5. Kembalikan Buku\n";
    cout << "6. Urutkan Buku (Tahun Terbit Menaik)\n";
    cout << "7. Hapus Data Buku (Penggeseran Array)\n";
    cout << "0. Keluar\n";

    cout << "---------------------------------------------\n";
}

// ==========================================
// 7. FUNGSI TAMBAH BUKU
// ==========================================

void tambahBuku(DaftarBuku daftar, Jumlah& n) {
    if (n >= MAX_BUKU) {
        cout << "[Info] Kapasitas penyimpanan "
             << "perpustakaan sudah penuh!\n";
        return;
    }

    cout << "--- TAMBAH DATA BUKU ---\n";

    string kodeBaru;

    while (true) {
        kodeBaru = inputStringValid(
            "Masukkan Kode Buku   : "
        );

        if (cariIndeksBuku(daftar, n, kodeBaru) == -1) {
            break;
        }

        cout << "[Error] Kode buku '" << kodeBaru
             << "' sudah terdaftar! Gunakan kode unik.\n";
    }

    daftar[n].kode = kodeBaru;

    daftar[n].judul = inputStringValid(
        "Masukkan Judul Buku  : "
    );

    daftar[n].penulis = inputStringValid(
        "Masukkan Penulis     : "
    );

    daftar[n].tahun = inputAngkaValid(
        "Masukkan Tahun Terbit (1900-2100): ",
        1900, 2100
    );

    daftar[n].stok = inputAngkaValid(
        "Masukkan Jumlah Stok (0-1000)    : ",
        0, 1000
    );

    n++;

    cout << "[Sukses] Buku berhasil ditambahkan ke daftar!\n";
}

// ==========================================
// 8. FUNGSI TAMPILKAN SEMUA BUKU
// ==========================================

void tampilkanSemuaBuku(
    const DaftarBuku daftar,
    Jumlah n
) {
    cout << "--- DAFTAR KOLEKSI BUKU ---\n";

    if (n == 0) {
        cout << "[Info] Belum ada data buku yang tersimpan.\n";
        return;
    }

    cout << "=================================================================================\n";

    cout << left
         << setw(12) << "Kode"
         << setw(28) << "Judul"
         << setw(22) << "Penulis"
         << setw(8) << "Tahun"
         << setw(8) << "Stok" << "\n";

    cout << "=================================================================================\n";

    // Menggunakan perulangan indeks array
    // untuk menghindari kesalahan range-based for
    for (Indeks i = 0; i < n; i++) {

        const Buku& b = daftar[i];

        cout << left
             << setw(12) << b.kode
             << setw(28) << b.judul
             << setw(22) << b.penulis
             << setw(8) << b.tahun
             << setw(8) << b.stok << "\n";
    }

    cout << "=================================================================================\n";
}

// ==========================================
// 9. FUNGSI CARI BUKU
// ==========================================

void cariBuku(const DaftarBuku daftar, Jumlah n) {
    cout << "--- CARI DATA BUKU ---\n";

    if (n == 0) {
        cout << "[Info] Data buku masih kosong.\n";
        return;
    }

    string kodeCari = inputStringValid(
        "Masukkan Kode Buku yang dicari: "
    );

    Indeks idx = cariIndeksBuku(
        daftar, n, kodeCari
    );

    if (idx != -1) {
        cout << "\n[Ditemukan] Detail Buku:\n";

        cout << "Kode    : " << daftar[idx].kode << "\n";
        cout << "Judul   : " << daftar[idx].judul << "\n";
        cout << "Penulis : " << daftar[idx].penulis << "\n";
        cout << "Tahun   : " << daftar[idx].tahun << "\n";
        cout << "Stok    : " << daftar[idx].stok << "\n";

    } else {
        cout << "[Info] Buku dengan kode '"
             << kodeCari << "' tidak ditemukan.\n";
    }
}

// ==========================================
// 10. FUNGSI PINJAM BUKU
// ==========================================

void pinjamBuku(DaftarBuku daftar, Jumlah n) {
    cout << "--- PEMINJAMAN BUKU ---\n";

    if (n == 0) {
        cout << "[Info] Data buku masih kosong.\n";
        return;
    }

    string kodePinjam = inputStringValid(
        "Masukkan Kode Buku yang dipinjam: "
    );

    Indeks idx = cariIndeksBuku(
        daftar, n, kodePinjam
    );

    if (idx == -1) {
        cout << "[Error] Kode buku tidak ditemukan.\n";

    } else if (daftar[idx].stok > 0) {

        daftar[idx].stok--;

        cout << "[Sukses] Buku '" << daftar[idx].judul
             << "' berhasil dipinjam. Sisa stok: "
             << daftar[idx].stok << "\n";

    } else {
        cout << "[Gagal] Stok buku '" << daftar[idx].judul
             << "' sedang kosong (0), tidak dapat dipinjam.\n";
    }
}

// ==========================================
// 11. FUNGSI KEMBALIKAN BUKU
// ==========================================

void kembalikanBuku(DaftarBuku daftar, Jumlah n) {
    cout << "--- PENGEMBALIAN BUKU ---\n";

    if (n == 0) {
        cout << "[Info] Data buku masih kosong.\n";
        return;
    }

    string kodeKembali = inputStringValid(
        "Masukkan Kode Buku yang dikembalikan: "
    );

    Indeks idx = cariIndeksBuku(
        daftar, n, kodeKembali
    );

    if (idx == -1) {
        cout << "[Error] Kode buku tidak ditemukan.\n";

    } else if (daftar[idx].stok < 1000) {

        daftar[idx].stok++;

        cout << "[Sukses] Buku '" << daftar[idx].judul
             << "' berhasil dikembalikan. Stok sekarang: "
             << daftar[idx].stok << "\n";

    } else {
        cout << "[Error] Stok buku sudah mencapai "
             << "batas maksimal (1000).\n";
    }
}

// ==========================================
// 12. FUNGSI URUTKAN BUKU (BUBBLE SORT)
// ==========================================

void urutkanBukuTahun(DaftarBuku daftar, Jumlah n) {
    cout << "--- URUTKAN BUKU (TAHUN MENAIK) ---\n";

    if (n < 2) {
        cout << "[Info] Minimal dibutuhkan 2 data buku "
             << "untuk diurutkan.\n";
        return;
    }

    // Proses pengurutan menggunakan Bubble Sort
    for (Indeks i = 0; i < n - 1; i++) {

        for (Indeks j = 0; j < n - i - 1; j++) {

            if (daftar[j].tahun > daftar[j + 1].tahun) {

                Buku temp = daftar[j];

                daftar[j] = daftar[j + 1];

                daftar[j + 1] = temp;
            }
        }
    }

    cout << "[Sukses] Daftar buku telah diurutkan "
         << "berdasarkan tahun terbit "
         << "(terlama ke terbaru).\n";

    tampilkanSemuaBuku(daftar, n);
}

// ==========================================
// 13. FUNGSI HAPUS BUKU
// ==========================================

void hapusBuku(DaftarBuku daftar, Jumlah& n) {
    cout << "--- HAPUS DATA BUKU ---\n";

    if (n == 0) {
        cout << "[Info] Data buku masih kosong.\n";
        return;
    }

    string kodeHapus = inputStringValid(
        "Masukkan Kode Buku yang akan dihapus: "
    );

    Indeks idx = cariIndeksBuku(
        daftar, n, kodeHapus
    );

    if (idx == -1) {
        cout << "[Error] Kode buku tidak ditemukan.\n";
        return;
    }

    string judulDihapus = daftar[idx].judul;

    // Menggeser elemen array ke kiri
    for (Indeks i = idx; i < n - 1; i++) {
        daftar[i] = daftar[i + 1];
    }

    n--;

    cout << "[Sukses] Buku '" << judulDihapus
         << "' berhasil dihapus dari daftar.\n";
}
