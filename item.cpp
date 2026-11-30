#include "item.h"
#include "logika.h"

// Efek Multi-Ball: aktifkan bola lain dari posisi bola yang sedang main
static void efekMultiBall() {
    int asal = -1;
    for (int i = 0; i < JUMLAH_BOLA; i++) {
        if (bolaAktif[i]) {
            asal = i;
            break;
        }
    }
    if (asal == -1) {
        return;
    }
    for (int i = 0; i < JUMLAH_BOLA; i++) {
        if (!bolaAktif[i]) {
            bolaX[i] = bolaX[asal];
            bolaY[i] = bolaY[asal];
            arahY[i] = -1;
            if (i % 2 == 0) {
                arahX[i] = -1;
            } else {
                arahX[i] = 1;
            }
            bolaAktif[i] = true;
        }
    }
}

void resetItem() {
    itemX = 0;
    itemY = 0;
    itemJenis = 0;
    itemAktif = false;
}

// Hanya satu item dalam satu waktu
void munculkanItem(int x, int y, int jenis) {
    if (!itemAktif) {
        itemX = x;
        itemY = y;
        itemJenis = jenis;
        itemAktif = true;
    }
}

// Item jatuh 1 baris tiap 4 putaran; jika tertangkap paddle maka efek jalan
void updateItem() {
    static int hitung = 0;

    if (!itemAktif) {
        return;
    }

    hitung++;
    if (hitung % 4 != 0) {
        return;
    }

    itemY++;

    if (itemY >= C_PADDLE_Y) {
        if (itemY == C_PADDLE_Y &&
            itemX >= paddleX &&
            itemX < paddleX + C_LEBAR_PADDLE) {
            switch (itemJenis) {
                case 2:
                    tambahWaktu(WAKTU_AWAL / 12);   // setara +5 dari 60 detik
                    break;
                case 3:
                    efekMultiBall();
                    break;
                default:
                    break;
            }
        }
        itemAktif = false;
    }
}
