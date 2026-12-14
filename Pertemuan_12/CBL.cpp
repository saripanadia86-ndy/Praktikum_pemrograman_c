
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cctype>
#include <limits>

using namespace std;

struct Kontak {
    string nama;
    string telepon;
    string email;
};

const int MAKS = 1000;

Kontak data[MAKS];
int jumlah = 0;

// Mengubah huruf menjadi kecil
string hurufKecil(string teks) {
    for (int i = 0; i < teks.length(); i++) {
        teks[i] = tolower(teks[i]);
    }
    return teks;
}

// Memeriksa apakah field valid
bool valid(string teks) {
    return !teks.empty() && teks.find('|') == string::npos;
}

// Membaca data dari berkas
void muatData() {
    ifstream file("kontak.txt");
    string baris;

    jumlah = 0;

    while (getline(file, baris) && jumlah < MAKS) {
        stringstream ss(baris);
        Kontak k;

        if (getline(ss, k.nama, '|') &&
            getline(ss, k.telepon, '|') &&
            getline(ss, k.email) &&
            valid(k.nama) && valid(k.telepon) &&
            valid(k.email)) {

            data[jumlah] = k;
            jumlah++;
        }
    }

    file.close();
}

// Menyimpan data ke berkas
void simpanData() {
    ofstream file("kontak.txt", ios::trunc);

    if (!file.is_open()) {
        cout << "Gagal menyimpan data!\n";
        return;
    }

    for (int i = 0; i < jumlah; i++) {
        file << data[i].nama << "|"
             << data[i].telepon << "|"
             << data[i].email << "\n";
    }

    file.close();
}

// Menampilkan semua kontak
void tampilkanKontak() {
    cout << "\n=== DAFTAR KONTAK ===\n";

    if (jumlah == 0) {
        cout << "Belum ada kontak.\n";
        return;
    }

    for (int i = 0; i < jumlah; i++) {
        cout << "\nKontak ke-" << i + 1 << endl;
        cout << "Nama    : " << data[i].nama << endl;
        cout << "Telepon : " << data[i].telepon << endl;
        cout << "Email   : " << data[i].email << endl;
    }
}

// Menambahkan kontak
void tambahKontak() {
    if (jumlah >= MAKS) {
        cout << "Kapasitas kontak sudah penuh!\n";
        return;
    }

    Kontak k;

    cout << "\n=== TAMBAH KONTAK ===\n";

    cout << "Nama    : ";
    getline(cin, k.nama);

    cout << "Telepon : ";
    getline(cin, k.telepon);

    cout << "Email   : ";
    getline(cin, k.email);

    if (!valid(k.nama) || !valid(k.telepon) ||
        !valid(k.email)) {
        cout << "Data tidak boleh kosong atau mengandung tanda |!\n";
        return;
    }

    data[jumlah] = k;
    jumlah++;

    simpanData();

    cout << "Kontak berhasil ditambahkan!\n";
}

// Mencari kontak berdasarkan nama
void cariKontak() {
    string nama;
    bool ditemukan = false;

    cout << "\nMasukkan nama yang dicari: ";
    getline(cin, nama);

    for (int i = 0; i < jumlah; i++) {
        if (hurufKecil(data[i].nama).find(hurufKecil(nama))
            != string::npos) {

            cout << "\nNama    : " << data[i].nama << endl;
            cout << "Telepon : " << data[i].telepon << endl;
            cout << "Email   : " << data[i].email << endl;

            ditemukan = true;
        }
    }

    if (!ditemukan) {
        cout << "Kontak tidak ditemukan.\n";
    }
}

// Menghapus kontak berdasarkan nama
void hapusKontak() {
    string nama;
    bool ditemukan = false;

    cout << "\nMasukkan nama kontak yang dihapus: ";
    getline(cin, nama);

    for (int i = 0; i < jumlah; i++) {
        if (hurufKecil(data[i].nama) == hurufKecil(nama)) {

            for (int j = i; j < jumlah - 1; j++) {
                data[j] = data[j + 1];
            }

            jumlah--;
            simpanData();

            cout << "Kontak berhasil dihapus!\n";
            ditemukan = true;
            break;
        }
    }

    if (!ditemukan) {
        cout << "Kontak tidak ditemukan.\n";
    }
}

// Program utama
int main() {
    int pilihan;

    muatData();

    do {
        cout << "\n============================\n";
        cout << "     DATABASE KONTAK\n";
        cout << "============================\n";
        cout << "1. Tambah Kontak\n";
        cout << "2. Tampilkan Kontak\n";
        cout << "3. Cari Kontak\n";
        cout << "4. Hapus Kontak\n";
        cout << "5. Keluar\n";
        cout << "============================\n";
        cout << "Pilih menu: ";

        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Pilihan harus berupa angka!\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (pilihan) {
            case 1:
                tambahKontak();
                break;

            case 2:
                tampilkanKontak();
                break;

            case 3:
                cariKontak();
                break;

            case 4:
                hapusKontak();
                break;

            case 5:
                cout << "Terima kasih. Program selesai.\n";
                break;

            default:
                cout << "Pilihan tidak tersedia!\n";
        }

    } while (pilihan != 5);

    return 0;
}
