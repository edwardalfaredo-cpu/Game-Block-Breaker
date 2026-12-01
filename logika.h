#ifndef LOGIKA_H
#define LOGIKA_H

#include "data.h"

// ===== PENYESUAIAN: samakan angka ini dengan tampilan/bola teman =====
const int C_LEBAR_LAYAR  = 60;   // lebar area permainan (kolom)
const int C_LEBAR_BALOK  = 6;    // lebar 1 balok di layar (kolom)
const int C_LEBAR_PADDLE = 9;    // lebar paddle
const int C_PADDLE_Y     = 20;   // baris paddle di layar
const int C_DELAY_US     = 50000; // jeda 1 putaran (50 ms)
// =====================================================================

// ----- Bagian Orang C -----
void isiBalok();
void resetPermainan();
int  hitungBalokSisa();
void gerakPaddle(int tombol);
void balokHancur(int baris, int kolom);
void kurangiNyawa();
void tambahWaktu(int putaran);
bool gameSelesai();
void jalankanGame();

// ----- Dibuat teman (tampilan dan bola). Sesuaikan nama jika berbeda -----
void gambarPermainan();
void updateBola();

#endif
