#include "tampilan.h"
#include "data.h"
#include "logika.h"
#include "highscore.h"

int main() {
    mulaiTampilan();
    bacaHighScore();

    bool jalan = true;
    while (jalan) {
        int pilih = menuUtama();

        switch (pilih) {
            case MENU_MULAI:
                jalankanGame();
                if (nyawa <= 0 || waktuSisa <= 0) {
                    tampilGameOver(nyawa > 0);     // true = waktu habis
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