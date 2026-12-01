#include "tampilan.h"
#include "data.h"
#include "logika.h"
#include "tabrakan.h"
#include "highscore.h"

// Dibuat oleh Orang A: pintu masuk program (menu utama)
// Sudah disambungkan dengan Orang B (bola/tabrakan) dan Orang C (logika/high score)

int main() {
    mulaiTampilan();
    bacaHighScore();            // baca highscore.txt saat program mulai

    bool jalan = true;
    while (jalan) {
        int pilih = menuUtama();

        switch (pilih) {
            case MENU_MULAI:
                resetPermainan();   // reset skor, nyawa, waktu, balok, bola
                jalankanGame();     // game loop (sampai selesai atau tekan 'q')

                // gameSelesai() false berarti pemain keluar dengan tombol 'q'
                if (gameSelesai()) {
                    if (blokHabis()) {
                        tampilPesan("SELAMAT! Semua balok hancur!");
                    } else {
                        // nyawa > 0 berarti game berakhir karena waktu habis
                        tampilGameOver(nyawa > 0);
                    }

                    // cek apakah skor masuk 5 besar
                    bacaHighScore();
                    if (skor > skorTop[JUMLAH_TOP - 1]) {
                        string nama = mintaNama();
                        tambahHighScore(nama, skor);
                    }
                }
                break;
            case MENU_SKOR:
                bacaHighScore();
                tampilHighScore();
                break;
            case MENU_CARA:
                tampilHowToPlay();
                break;
            case MENU_KELUAR:
                jalan = false;
                break;
        }
    }

    akhiriTampilan();
    return 0;
}