
#include <iostream>
#include <iomanip>
#include <algorithm>
#include "mahasiswa.h"

using namespace std;

// Fungsi input mahasiswa
void inputMahasiswa(vector<Mahasiswa>& data) {
    int n;

    cout << "Jumlah mahasiswa: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        Mahasiswa m;

        cout << "\nMahasiswa ke-" << i + 1 << endl;

        cout << "NIM  : ";
        cin >> m.nim;

        cout << "Nama : ";
        cin.ignore();
        getline(cin, m.nama);

        cout << "IPK  : ";
        cin >> m.ipk;

        data.push_back(m);
    }
}

// Fungsi menampilkan mahasiswa
void tampilMahasiswa(const vector<Mahasiswa>& data) {
    cout << "\nDAFTAR NILAI MAHASISWA\n";

    cout << left << setw(15) << "NIM"
         << setw(20) << "Nama"
         << "IPK" << endl;

    for (int i = 0; i < data.size(); i++) {
        cout << left << setw(15) << data[i].nim
             << setw(20) << data[i].nama
             << fixed << setprecision(2)
             << data[i].ipk << endl;
    }
}

// Fungsi menghitung rata-rata IPK
double rataRataIPK(const vector<Mahasiswa>& data) {
    if (data.empty()) {
        return 0;
    }

    double total = 0;

    for (int i = 0; i < data.size(); i++) {
        total += data[i].ipk;
    }

    return total / data.size();
}

// Fungsi mengurutkan berdasarkan IPK tertinggi
void urutkanMahasiswa(vector<Mahasiswa>& data) {
    sort(data.begin(), data.end(),
        [](const Mahasiswa& a, const Mahasiswa& b) {
            return a.ipk > b.ipk;
        });
}

// Fungsi mencari mahasiswa berdasarkan NIM
void cariMahasiswa(const vector<Mahasiswa>& data) {
    string cari;
    bool ditemukan = false;

    cout << "\nMasukkan NIM yang dicari: ";
    cin >> cari;

    for (int i = 0; i < data.size(); i++) {
        if (data[i].nim == cari) {
            cout << "\nData ditemukan!\n";
            cout << "NIM  : " << data[i].nim << endl;
            cout << "Nama : " << data[i].nama << endl;
            cout << "IPK  : " << data[i].ipk << endl;

            ditemukan = true;
            break;
        }
    }

    if (!ditemukan) {
        cout << "Mahasiswa tidak ditemukan.\n";
    }
}
