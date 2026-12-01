#include <iostream>
#include <fstream>
#include <string>
#include "highscore.h"
using namespace std;

// P10: baca highscore.txt ke namaTop[] dan skorTop[]
// Format tiap baris: skor spasi nama   (contoh: 120 Budi Santoso)
void bacaHighScore() {
    string baris;
    int jumlah = 0;

    // isi awal (jika file belum ada atau kurang dari JUMLAH_TOP baris)
    for (int i = 0; i < JUMLAH_TOP; i++) {
        namaTop[i] = "---";
        skorTop[i] = 0;
    }

    ifstream file("highscore.txt");
    if (!file.is_open()) {
        return;
    }

    while (getline(file, baris) && jumlah < JUMLAH_TOP) {
        int pos = baris.find(' ');
        if (pos > 0) {
            skorTop[jumlah] = stoi(baris.substr(0, pos));
            namaTop[jumlah] = baris.substr(pos + 1);
            jumlah++;
        }
    }
    file.close();
}

// P10: tulis highscore.txt
void simpanHighScore() {
    ofstream file("highscore.txt");
    if (!file.is_open()) {
        return;
    }
    for (int i = 0; i < JUMLAH_TOP; i++) {
        file << skorTop[i] << " " << namaTop[i] << endl;
    }
    file.close();
}

// P7: bubble sort (tanda dibalik agar skor terbesar di atas)
void urutkanHighScore() {
    for (int i = 0; i < JUMLAH_TOP - 1; i++) {
        for (int j = 0; j < JUMLAH_TOP - i - 1; j++) {
            if (skorTop[j] < skorTop[j + 1]) {
                int tempSkor = skorTop[j];
                skorTop[j] = skorTop[j + 1];
                skorTop[j + 1] = tempSkor;

                string tempNama = namaTop[j];
                namaTop[j] = namaTop[j + 1];
                namaTop[j + 1] = tempNama;
            }
        }
    }
}

// Masukkan skor baru jika lebih besar dari skor terendah di Top
void tambahHighScore(string nama, int skorBaru) {
    bacaHighScore();

    if (skorBaru > skorTop[JUMLAH_TOP - 1]) {
        skorTop[JUMLAH_TOP - 1] = skorBaru;
        namaTop[JUMLAH_TOP - 1] = nama;
        urutkanHighScore();
        simpanHighScore();
    }
}
