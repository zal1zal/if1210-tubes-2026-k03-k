#ifndef PAGEMANAGEMENT_H
#define PAGEMANAGEMENT_H

#include "../header/boolean.h"
#include "../header/database.h"
#include "../header/web-graph.h"
#include "../header/open-page.h"
#include "../header/warna.h"

typedef struct {
    char tempWord[MAX_CONTENT];
    char targetUrl[MAX_URL];
    WebPage tempPage;
} PageManager;

/*
I.S. : DB terdefinisi, url terdefinisi
F.S. : Mengembalikan indeks halaman dengan url di DB jika ditemukan, -1 jika tidak
*/
int findPageIdx(WebDatabase *DB, const char *url);

/*
I.S. : DB terdefinisi
F.S. : Mengembalikan ID tertinggi dari seluruh halaman di DB, 0 jika kosong
*/
int getMaxId(WebDatabase *DB);

/*
I.S. : G terdefinisi, targetId valid
F.S. : Semua relasi (edge) masuk dan keluar yang melibatkan targetId di G diatur menjadi false
*/
void clearGraphEdges(WebGraph *G, int targetId);

/*
I.S. : DB, G, dan PM terdefinisi, url baru terdefinisi
F.S. : Halaman baru dengan url terdaftar di DB, terhubung di G, dengan isi default
*/
void addPage(WebDatabase *DB, WebGraph *G, PageManager *PM, char *url);

/*
I.S. : DB, G, C, PM terdefinisi, url valid terdefinisi
F.S. : Mengubah isi atau relasi halaman url di DB, memperbarui G, dan menghapus cache C terkait
*/
void editPage(WebDatabase *DB, WebGraph *G, CacheMap *C, PageManager *PM, char *url);

/*
I.S. : DB, G, C terdefinisi, url valid terdefinisi
F.S. : Menghapus halaman url dari DB, membersihkan relasinya di G, dan menghapus cache C terkait
*/
void deletePage(WebDatabase *DB, WebGraph *G, CacheMap *C, char *url);

#endif