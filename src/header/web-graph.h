#ifndef WEBGRAPH_H
#define WEBGRAPH_H

#include "../header/open-page.h"
#include "../header/graph-database.h"
#include "../header/back-forward.h"

/*
I.S. : G terdefinisi, currentId valid
F.S. : Menampilkan daftar link halaman web yang terhubung dari currentId ke layar
*/
void displayLinkedPages(WebGraph G, int currentId);

/*
I.S. : G terdefinisi, currentId valid, sequenceNum berupa nomor urutan link
F.S. : Mengembalikan ID halaman tujuan ke-sequenceNum dari currentId, atau -1 jika tidak ditemukan
*/
int getLinkedId(WebGraph G, int currentId, int sequenceNum);

/*
I.S. : Seluruh database dan cache terdefinisi, str berisi input/pilihan link
F.S. : Membuka halaman terhubung dari link yang dipilih dalam str jika valid dan memperbarui riwayat navigasi tab
*/
void openLinkedPage(WebDatabase *DB, CacheMap *C, WebGraph *G, GlobalHistory *H, HistoryStack *backStack, HistoryStack *forwardStack, char *currentURL, char *str);

#endif
