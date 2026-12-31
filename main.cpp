#include <iostream>
#include <string>
#include "fakultas.h"

using namespace std;

// Membaca satu kata. Kalau ada spasi, minta input ulang
void bacaInput(string &teks) {
    char huruf;
    int lebih = 1;

    while (lebih > 0) {
        cin >> teks;
        lebih = 0;
        huruf = ' ';

        // Periksa sisa ketikan di baris yang sama
        while (cin >> noskipws >> huruf && huruf != '\n') {
            if (huruf != ' ' && huruf != '\t' && huruf != '\r') {
                lebih++;
            }
        }

        cin >> skipws;

        if (lebih > 0) {
            cout << "PERINGATAN: tidak boleh pakai spasi, gunakan _" << endl;
            cout << "Contoh: teknologi_informasi" << endl;
            cout << "Coba lagi: ";
        }
    }
}

int main() {
    ListParent L;
    createList(L);

    string pil = "";

    string jur, mat, jur2, mat2;

    while (pil != "0" && cin) {
        cout << "\n============================================\n";
        cout << " SISTEM MANAJEMEN JURUSAN DAN MATA KULIAH\n";
        cout << "============================================\n";

        cout << "1.  Tambahkan Jurusan\n";
        cout << "2.  Tambahkan Mata Kuliah ke Jurusan\n";
        cout << "3.  Hapus Jurusan\n";
        cout << "4.  Hapus Mata Kuliah dari Jurusan\n";
        cout << "5.  Cari Jurusan\n";
        cout << "6.  Cari Mata Kuliah pada Jurusan\n";
        cout << "7.  Cari Relasi Jurusan dan Mata Kuliah\n";
        cout << "8.  Tampilkan Semua Jurusan\n";
        cout << "9.  Tampilkan Mata Kuliah dari Jurusan\n";
        cout << "10. Tampilkan Jurusan yang Memiliki Mata Kuliah\n";
        cout << "11. Tampilkan Semua Relasi Jurusan - Mata Kuliah\n";
        cout << "12. Tampilkan Semua Relasi Mata Kuliah - Jurusan\n";
        cout << "13. Hitung Mata Kuliah dari Jurusan\n";
        cout << "14. Hitung Jurusan yang Memiliki Mata Kuliah\n";
        cout << "15. Hitung Mata Kuliah Tanpa Jurusan\n";
        cout << "16. Hitung Jurusan Tanpa Mata Kuliah\n";
        cout << "17. Edit Relasi Jurusan dan Mata Kuliah\n";
        cout << "18. Statistik Sistem\n";
        cout << "0.  Keluar\n";

        cout << "Pilih menu: ";

        bacaInput(pil);

        // 1. Insert Jurusan
        if (pil == "1") {
            cout << "Nama jurusan: ";
            bacaInput(jur);

            insertJurusan(L, jur);
        }

        // 2. Insert Mata Kuliah
        else if (pil == "2") {
            cout << "Nama jurusan: ";
            bacaInput(jur);

            cout << "Nama mata kuliah: ";
            bacaInput(mat);

            insertMatkul(L, jur, mat);
        }

        // 3. Delete Jurusan
        else if (pil == "3") {
            cout << "Nama jurusan: ";
            bacaInput(jur);

            deleteJurusan(L, jur);
        }

        // 4. Delete Mata Kuliah
        else if (pil == "4") {
            cout << "Nama jurusan: ";
            bacaInput(jur);

            cout << "Nama mata kuliah: ";
            bacaInput(mat);

            deleteMatkul(L, jur, mat);
        }

        // 5. Search Jurusan
        else if (pil == "5") {
            cout << "Nama jurusan: ";
            bacaInput(jur);

            adrParent P = nullptr;
            findJurusan(L, jur, P);

            if (P != nullptr) {
                cout << "Jurusan ditemukan: "
                     << P->namaJurusan << endl;
            } else {
                cout << "Jurusan tidak ditemukan." << endl;
            }
        }

        // 6. Search Mata Kuliah
        else if (pil == "6") {
            cout << "Nama jurusan: ";
            bacaInput(jur);

            cout << "Nama mata kuliah: ";
            bacaInput(mat);

            adrParent P = nullptr;
            adrChild C = nullptr;

            findJurusan(L, jur, P);

            if (P != nullptr) {
                findMatkul(P, mat, C);

                if (C != nullptr) {
                    cout << "Mata kuliah ditemukan: "
                         << C->namaMatkul << endl;
                } else {
                    cout << "Mata kuliah tidak ditemukan." << endl;
                }
            } else {
                cout << "Jurusan tidak ditemukan." << endl;
            }
        }

        // 7. Search Relasi
        else if (pil == "7") {
            cout << "Nama jurusan: ";
            bacaInput(jur);

            cout << "Nama mata kuliah: ";
            bacaInput(mat);

            if (findRelasi(L, jur, mat)) {
                cout << "Relasi ditemukan." << endl;
            } else {
                cout << "Relasi tidak ditemukan." << endl;
            }
        }

        // 8. Show Semua Jurusan
        else if (pil == "8") {
            showJurusan(L);
        }

        // 9. Show Mata Kuliah
        else if (pil == "9") {
            cout << "Nama jurusan: ";
            bacaInput(jur);

            showMatkul(L, jur);
        }

        // 10. Show Jurusan dari Mata Kuliah
        else if (pil == "10") {
            cout << "Nama mata kuliah: ";
            bacaInput(mat);

            showJurusanFromMatkul(L, mat);
        }

        // 11. Show Semua Relasi Jurusan - Mata Kuliah
        else if (pil == "11") {
            showAllJurusanMatkul(L);
        }

        // 12. Show Semua Relasi Mata Kuliah - Jurusan
        else if (pil == "12") {
            showAllMatkulJurusan(L);
        }

        // 13. Count Mata Kuliah dari Jurusan
        else if (pil == "13") {
            cout << "Nama jurusan: ";
            bacaInput(jur);

            int total = countChildFromParent(L, jur);

            if (total == -1) {
                cout << "Jurusan tidak ditemukan." << endl;
            } else {
                cout << "Jumlah mata kuliah pada "
                     << jur << ": " << total << endl;
            }
        }

        // 14. Count Jurusan yang Memiliki Mata Kuliah
        else if (pil == "14") {
            cout << "Nama mata kuliah: ";
            bacaInput(mat);

            cout << "Jumlah jurusan yang memiliki "
                 << mat << ": "
                 << countParentFromChild(L, mat) << endl;
        }

        // 15. Count Mata Kuliah Tanpa Jurusan
        else if (pil == "15") {
            cout << "Jumlah mata kuliah tanpa jurusan: "
                 << countMatkulNoParent(L) << endl;

            cout << "(Pada model List to List, Child harus "
                 << "berada di bawah Parent.)" << endl;
        }

        // 16. Count Jurusan Tanpa Mata Kuliah
        else if (pil == "16") {
            cout << "Jumlah jurusan tanpa mata kuliah: "
                 << countJurusanNoChild(L) << endl;
        }

        // 17. Edit Relasi
        else if (pil == "17") {
            cout << "Jurusan lama: ";
            bacaInput(jur);

            cout << "Mata kuliah lama: ";
            bacaInput(mat);

            cout << "Jurusan baru: ";
            bacaInput(jur2);

            cout << "Nama mata kuliah baru: ";
            bacaInput(mat2);

            editRelasi(L, jur, mat, jur2, mat2);
        }

        // 18. Statistik
        else if (pil == "18") {
            showStatistik(L);
        }

        else if (pil != "0") {
            cout << "Pilihan tidak tersedia." << endl;
        }
    }

    cout << "Program selesai." << endl;
}
