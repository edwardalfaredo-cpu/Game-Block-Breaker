#include <ncurses.h>
#include <unistd.h>
#include "logika.h"
#include "item.h"

// P4 (nested loop) + P6 (array 2D): isi semua balok
void isiBalok() {
    for (int i = 0; i < BARIS_BALOK; i++) {
        for (int j = 0; j < KOLOM_BALOK; j++) {
            balok[i][j] = 1;
        }
    }
}

// Reset seluruh status permainan
void resetPermainan() {
    isiBalok();
    paddleX   = (C_LEBAR_LAYAR - C_LEBAR_PADDLE) / 2;
    skor      = 0;
    nyawa     = NYAWA_AWAL;
    waktuSisa = WAKTU_AWAL;
    resetItem();
}

// P4 (nested loop): hitung balok yang masih ada
int hitungBalokSisa() {
    int sisa = 0;
    for (int i = 0; i < BARIS_BALOK; i++) {
        for (int j = 0; j < KOLOM_BALOK; j++) {
            if (balok[i][j] == 1) {
                sisa++;
            }
        }
    }
    return sisa;
}

// P11 (KEY_LEFT, KEY_RIGHT) + P3 (switch): geser paddle
void gerakPaddle(int tombol) {
    switch (tombol) {
        case KEY_LEFT:
            paddleX -= 2;
            if (paddleX < 0) {
                paddleX = 0;
            }
            break;
        case KEY_RIGHT:
            paddleX += 2;
            if (paddleX > C_LEBAR_LAYAR - C_LEBAR_PADDLE) {
                paddleX = C_LEBAR_LAYAR - C_LEBAR_PADDLE;
            }
            break;
        default:
            break;
    }
}

// Dipanggil teman (bola) saat bola mengenai balok [baris][kolom]
void balokHancur(int baris, int kolom) {
    if (balok[baris][kolom] == 1) {
        balok[baris][kolom] = 0;
        skor += 10;

        // Sebagian balok menjatuhkan item (tanpa random, hanya P3)
        if ((baris + kolom) % 4 == 0) {
            int jenis = 2;                       // 2 = +Waktu
            if (((baris + kolom) / 4) % 2 == 1) {
                jenis = 3;                       // 3 = Multi-Ball
            }
            munculkanItem(kolom * C_LEBAR_BALOK + C_LEBAR_BALOK / 2, baris, jenis);
        }
    }
}

// Dipanggil teman (bola) saat bola jatuh
void kurangiNyawa() {
    nyawa--;
}

// waktuSisa dihitung dalam putaran
void tambahWaktu(int putaran) {
    waktuSisa += putaran;
}

// P3 (if): syarat game selesai
bool gameSelesai() {
    if (nyawa <= 0) {
        return true;
    }
    if (waktuSisa <= 0) {
        return true;
    }
    if (hitungBalokSisa() == 0) {
        return true;
    }
    return false;
}

// P4 (while, break) + P12 (usleep): game loop dan timer
void jalankanGame() {
    int tombol;

    nodelay(stdscr, TRUE);   // getch() tidak menunggu, agar loop terus berjalan

    while (!gameSelesai()) {
        tombol = getch();
        if (tombol == 'q') {
            break;
        }

        gerakPaddle(tombol);
        updateBola();
        updateItem();
        waktuSisa--;

        clear();
        gambarPermainan();
        refresh();

        usleep(C_DELAY_US);
    }

    nodelay(stdscr, FALSE);
}
