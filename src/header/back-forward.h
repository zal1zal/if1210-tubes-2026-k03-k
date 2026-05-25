#ifndef BACK_FORWARD_H
#define BACK_FORWARD_H

#include "../header/tab-history.h"
#include "../header/database.h"
#include "../header/cache.h"
#include "../header/web-graph.h"
#include "../header/open-page.h"
#include "../header/global-history.h"

/*
I.S. : Parameter riwayat dan database terdefinisi, newURL sembarang
F.S. : Membuka halaman baru newURL dan memperbarui status back/forward history
*/
void historyOpen(HistoryStack *backStack, HistoryStack *forwardStack, char *currentURL, char *newURL, WebDatabase W, CacheMap *C, WebGraph *G, GlobalHistory *H);

/*
I.S. : Parameter riwayat dan database terdefinisi, steps_str berisi jumlah langkah
F.S. : Berpindah mundur sebanyak langkah yang diminta dan menampilkan halaman tujuan
*/
void historyBack(HistoryStack *backStack, HistoryStack *forwardStack, char *currentURL, WebDatabase W, CacheMap *C, WebGraph *G, GlobalHistory *H, char *steps_str);
/*
I.S. : Parameter riwayat dan database terdefinisi, steps_str berisi jumlah langkah
F.S. : Berpindah maju sebanyak langkah yang diminta dan menampilkan halaman tujuan
*/
void historyForward(HistoryStack *backStack, HistoryStack *forwardStack, char *currentURL, WebDatabase W, CacheMap *C, WebGraph *G, GlobalHistory *H, char *steps_str);

#endif
