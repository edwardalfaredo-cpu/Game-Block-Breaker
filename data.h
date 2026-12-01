#ifndef DATA_H
#define DATA_H

#include <string>
using namespace std;

const int KOLOM_BALOK  = 8;
const int BARIS_BALOK  = 4;
const int LEBAR_BALOK  = 5;
const int LEBAR_ARENA  = 40;   
const int TINGGI_ARENA = 20;
const int LEBAR_PADDLE = 7;
const int JUMLAH_BOLA  = 3;
const int JUMLAH_TOP   = 5;    

const int NYAWA_AWAL        = 3;
const int PUTARAN_PER_DETIK = 20;                  
const int WAKTU_AWAL        = 60 * PUTARAN_PER_DETIK;   
const int WAKTU_TAMBAHAN    = 10 * PUTARAN_PER_DETIK; 

extern int paddleX;           

extern int  bolaX[JUMLAH_BOLA];
extern int  bolaY[JUMLAH_BOLA];
extern int  arahX[JUMLAH_BOLA];      
extern int  arahY[JUMLAH_BOLA];      
extern bool bolaAktif[JUMLAH_BOLA];  

extern int balok[BARIS_BALOK][KOLOM_BALOK];

extern int  itemX;
extern int  itemY;
extern int  itemJenis;    
extern bool itemAktif;

extern int skor;
extern int nyawa;         
extern int waktuSisa;      

extern string namaTop[JUMLAH_TOP];
extern int    skorTop[JUMLAH_TOP];

#endif