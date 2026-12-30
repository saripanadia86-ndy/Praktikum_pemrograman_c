
#include <iostream>
#include <vector>
#include "mahasiswa.h"

using namespace std;

int main() {
    vector<Mahasiswa> data;

    // Input data mahasiswa
    inputMahasiswa(data);

    // Menampilkan semua mahasiswa
    tampilMahasiswa(data);

    // Menghitung rata-rata IPK
    cout << "\nRata-rata IPK: "
         << rataRataIPK(data) << endl;

    // Mengurutkan mahasiswa
    urutkanMahasiswa(data);

    cout << "\nData setelah diurutkan:\n";
    tampilMahasiswa(data);

    // Mencari mahasiswa berdasarkan NIM
    cariMahasiswa(data);

    return 0;
}
