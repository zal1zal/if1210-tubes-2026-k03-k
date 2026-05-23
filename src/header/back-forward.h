#ifndef TAB_HISTORY_H
#define TAB_HISTORY_H

#include "../header/database.h"
#include "../header/cache.h"
#include "../header/web-graph.h"

#define MAX_HISTORY 30

typedef struct {
    char urls[MAX_HISTORY][255];
    int top;
} HistoryStack;

/*
I.S. : S sembarang
F.S. : S terdefinisi sebagai Stack kosong dengan top = -1
*/
void initStack(HistoryStack *S);

/*
I.S. : S terdefinisi
F.S. : Mengembalikan 1 jika S kosong, 0 sebaliknya
*/
int isEmpty(HistoryStack S);

/*
I.S. : S terdefinisi
F.S. : Mengembalikan 1 jika S penuh, 0 sebaliknya
*/
int isFull(HistoryStack S);

/*
I.S. : S terdefinisi, url sembarang
F.S. : url dimasukkan ke dalam S sebagai elemen top baru jika S tidak penuh
*/
void push(HistoryStack *S, char *url);

/*
I.S. : S terdefinisi
F.S. : Mengambil elemen top S dan menyimpannya di result, top berkurang 1
*/
void pop(HistoryStack *S, char *result);

/*
I.S. : Parameter riwayat dan database terdefinisi, newURL sembarang
F.S. : Membuka halaman baru newURL dan memperbarui status back/forward history
*/
void historyOpen(HistoryStack *backStack, HistoryStack *forwardStack, char *currentURL, char *newURL, WebDatabase W, CacheMap *C, WebGraph *G);

/*
I.S. : backStack, forwardStack, dan currentURL terdefinisi
F.S. : Menampilkan daftar riwayat penjelajahan ke layar
*/
void viewTabHistory(HistoryStack backStack, HistoryStack forwardStack, char *currentURL);

/*
I.S. : Parameter riwayat dan database terdefinisi, steps_str berisi jumlah langkah
F.S. : Berpindah mundur sebanyak langkah yang diminta dan menampilkan halaman tujuan
*/
void historyBack(HistoryStack *backStack, HistoryStack *forwardStack, char *currentURL, WebDatabase W, CacheMap *C, WebGraph *G, char *steps_str);

/*
I.S. : Parameter riwayat dan database terdefinisi, steps_str berisi jumlah langkah
F.S. : Berpindah maju sebanyak langkah yang diminta dan menampilkan halaman tujuan
*/
void historyForward(HistoryStack *backStack, HistoryStack *forwardStack, char *currentURL, WebDatabase W, CacheMap *C, WebGraph *G, char *steps_str);

#endif