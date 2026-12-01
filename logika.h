#ifndef LOGIKA_H
#define LOGIKA_H

#include "data.h"

// ===== PENYESUAIAN: nilai disamakan dengan data.h (supaya tidak beda ukuran) =====
const int C_LEBAR_LAYAR  = LEBAR_ARENA;       // lebar area permainan (kolom)
const int C_LEBAR_BALOK  = LEBAR_BALOK;       // lebar 1 balok (kolom)
const int C_LEBAR_PADDLE = LEBAR_PADDLE;      // lebar paddle
const int C_PADDLE_Y     = TINGGI_ARENA - 1;  // baris paddle
const int C_DELAY_US     = 50000;             // jeda 1 putaran (50 ms)
// ===================================================================================

// ----- Bagian Orang C -----
void isiBalok();                      // (versi lama, sekarang pakai initBalok() milik Orang B)
void resetPermainan();
int  hitungBalokSisa();
void gerakPaddle(int tombol);
void balokHancur(int baris, int kolom);   // (tidak dipakai, diganti hancurkanBalok() milik Orang B)
void kurangiNyawa();
void tambahWaktu(int putaran);
bool gameSelesai();
void jalankanGame();

// Catatan: gambarSemua() ada di tampilan.h (Orang A),
//          updateBola() ada di bola.h (Orang B).

#endif