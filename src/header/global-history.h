#ifndef GLOBAL_HISTORY_H
#define GLOBAL_HISTORY_H

#include "../header/database.h"

#define HISTORY_MAX_AMOUNT 20

#define HISTORY_TIME_MAX 10

typedef struct {
    char url[MAX_URL];
    char lastAccessTime[HISTORY_TIME_MAX];
} GlobalHistoryEntry;

typedef struct {
    GlobalHistoryEntry entries[HISTORY_MAX_AMOUNT];
    int count;
    int accessCounter;
} GlobalHistory;

/*
I.S. : H sembarang
F.S. : H terinisialisasi sebagai GlobalHistory kosong
*/
void initGlobalHistory(GlobalHistory *H);

/*
I.S. : H dan url terdefinisi
F.S. : Mencatat url ke dalam riwayat H. Jika url sudah ada, urutannya diperbarui menjadi yang paling baru
*/
void recordGlobalHistory(GlobalHistory *H, const char *url);

/*
I.S. : H terdefinisi
F.S. : Menampilkan daftar riwayat halaman yang berhasil diakses ke layar
*/
void displayGlobalHistory(GlobalHistory H);

#endif