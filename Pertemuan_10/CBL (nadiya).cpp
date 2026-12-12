
#include <iostream>
#include <iomanip>
#include <limits>

using namespace std;

const int MIN_DIM = 1;
const int MAX_DIM = 40;
const int MIN_PIKSEL = 0;
const int MAX_PIKSEL = 255;

int clampPiksel(int nilai) {
    if (nilai < MIN_PIKSEL) return MIN_PIKSEL;
    if (nilai > MAX_PIKSEL) return MAX_PIKSEL;
    return nilai;
}

void bersihkanInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int bacaIntRentang(const string& prompt, int minVal, int maxVal) {
    int nilai;

    while (true) {
        cout << prompt;

        if (cin >> nilai && nilai >= minVal && nilai <= maxVal) {
            return nilai;
        }

        cout << "Input tidak valid! Masukkan angka antara "
             << minVal << " sampai " << maxVal << ".\n";

        bersihkanInput();
    }
}

int bacaInt(const string& prompt) {
    int nilai;

    while (true) {
        cout << prompt;

        if (cin >> nilai) {
            return nilai;
        }

        cout << "Input tidak valid! Masukkan bilangan bulat.\n";
        bersihkanInput();
    }
}

int** buatCitra(int baris, int kolom) {
    int** citra = new int*[baris];

    for (int i = 0; i < baris; ++i) {
        citra[i] = new int[kolom];

        for (int j = 0; j < kolom; ++j) {
            citra[i][j] = 0;
        }
    }

    return citra;
}

void hapusCitra(int** citra, int baris) {
    if (citra == nullptr) return;

    for (int i = 0; i < baris; ++i) {
        delete[] citra[i];
    }

    delete[] citra;
}

void inputCitra(int** citra, int baris, int kolom) {
    cout << "\nMasukkan nilai piksel (" << MIN_PIKSEL << "-"
         << MAX_PIKSEL << ") untuk ukuran "
         << baris << "x" << kolom << ":\n";

    for (int i = 0; i < baris; ++i) {
        for (int j = 0; j < kolom; ++j) {
            cout << "Piksel [" << i << "][" << j << "]: ";
            citra[i][j] = bacaIntRentang("", MIN_PIKSEL, MAX_PIKSEL);
        }
    }
}

void tampilkanCitra(int** const citra, int baris, int kolom) {
    cout << "\nCitra saat ini (" << baris << "x" << kolom << "):\n";

    for (int i = 0; i < baris; ++i) {
        for (int j = 0; j < kolom; ++j) {
            cout << setw(4) << citra[i][j];
        }

        cout << '\n';
    }
}

void operasiInvers(int** citra, int baris, int kolom) {
    for (int i = 0; i < baris; ++i) {
        for (int j = 0; j < kolom; ++j) {
            citra[i][j] = clampPiksel(MAX_PIKSEL - citra[i][j]);
        }
    }
}

void operasiKecerahan(int** citra, int baris, int kolom, int delta) {
    for (int i = 0; i < baris; ++i) {
        for (int j = 0; j < kolom; ++j) {
            citra[i][j] = clampPiksel(citra[i][j] + delta);
        }
    }
}

void operasiThreshold(int** citra, int baris, int kolom, int ambang) {
    for (int i = 0; i < baris; ++i) {
        for (int j = 0; j < kolom; ++j) {
            citra[i][j] = (citra[i][j] >= ambang)
                          ? MAX_PIKSEL : MIN_PIKSEL;
        }
    }
}

void operasiFlipHorizontal(int** citra, int baris, int kolom) {
    for (int i = 0; i < baris; ++i) {
        int kiri = 0;
        int kanan = kolom - 1;

        while (kiri < kanan) {
            int temp = citra[i][kiri];
            citra[i][kiri] = citra[i][kanan];
            citra[i][kanan] = temp;

            ++kiri;
            --kanan;
        }
    }
}

void hitungStatistik(const int* const* citra, int baris, int kolom,
                     int& nilaiMin, int& nilaiMax, double& rataRata) {
    nilaiMin = citra[0][0];
    nilaiMax = citra[0][0];

    long long total = 0;

    for (int i = 0; i < baris; ++i) {
        for (int j = 0; j < kolom; ++j) {
            int val = citra[i][j];

            if (val < nilaiMin) nilaiMin = val;
            if (val > nilaiMax) nilaiMax = val;

            total += val;
        }
    }

    rataRata = static_cast<double>(total) / (baris * kolom);
}

int main() {
    cout << "=== APLIKASI PENGOLAHAN CITRA GRAYSCALE ===\n";

    int baris = bacaIntRentang(
        "Masukkan jumlah baris (1-40): ", MIN_DIM, MAX_DIM
    );

    int kolom = bacaIntRentang(
        "Masukkan jumlah kolom (1-40): ", MIN_DIM, MAX_DIM
    );

    int** citra = buatCitra(baris, kolom);

    inputCitra(citra, baris, kolom);
    tampilkanCitra(citra, baris, kolom);

    int pilihan = 0;

    do {
        cout << "\n--- MENU OPERASI ---\n";
        cout << "1. Invers\n";
        cout << "2. Kecerahan (Brightness)\n";
        cout << "3. Threshold\n";
        cout << "4. Flip Horizontal\n";
        cout << "5. Statistik (Min, Max, Rata-rata)\n";
        cout << "6. Tampilkan Citra\n";
        cout << "7. Input Ulang Citra / Ubah Ukuran\n";
        cout << "0. Keluar\n";

        pilihan = bacaInt("Pilih menu: ");

        switch (pilihan) {
            case 1:
                operasiInvers(citra, baris, kolom);

                cout << "Operasi Invers berhasil diterapkan.\n";
                tampilkanCitra(citra, baris, kolom);
                break;

            case 2: {
                int delta = bacaInt(
                    "Masukkan nilai delta kecerahan (bisa negatif/positif): "
                );

                operasiKecerahan(citra, baris, kolom, delta);

                cout << "Operasi Kecerahan berhasil diterapkan.\n";
                tampilkanCitra(citra, baris, kolom);
                break;
            }

            case 3: {
                int ambang = bacaInt(
                    "Masukkan nilai ambang (threshold): "
                );

                operasiThreshold(citra, baris, kolom, ambang);

                cout << "Operasi Threshold berhasil diterapkan.\n";
                tampilkanCitra(citra, baris, kolom);
                break;
            }

            case 4:
                operasiFlipHorizontal(citra, baris, kolom);

                cout << "Operasi Flip Horizontal berhasil diterapkan.\n";
                tampilkanCitra(citra, baris, kolom);
                break;

            case 5: {
                int minVal = 0;
                int maxVal = 0;
                double rata2 = 0.0;

                hitungStatistik(
                    citra, baris, kolom, minVal, maxVal, rata2
                );

                cout << "\n--- STATISTIK CITRA ---\n";
                cout << "Minimum   : " << minVal << '\n';
                cout << "Maksimum  : " << maxVal << '\n';

                cout << fixed << setprecision(2);
                cout << "Rata-rata : " << rata2 << '\n';
                break;
            }

            case 6:
                tampilkanCitra(citra, baris, kolom);
                break;

            case 7:
                hapusCitra(citra, baris);

                baris = bacaIntRentang(
                    "Masukkan jumlah baris baru (1-40): ",
                    MIN_DIM, MAX_DIM
                );

                kolom = bacaIntRentang(
                    "Masukkan jumlah kolom baru (1-40): ",
                    MIN_DIM, MAX_DIM
                );

                citra = buatCitra(baris, kolom);

                inputCitra(citra, baris, kolom);
                tampilkanCitra(citra, baris, kolom);
                break;

            case 0:
                cout << "Terima kasih. Program selesai.\n";
                break;

            default:
                cout << "Pilihan menu tidak tersedia.\n";
                break;
        }

    } while (pilihan != 0);

    hapusCitra(citra, baris);

    return 0;
}
