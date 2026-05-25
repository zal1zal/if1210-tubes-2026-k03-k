#ifndef OPENPAGE_H
#define OPENPAGE_H

#include <stdlib.h>
#include "../header/database.h"
#include "../header/cache.h"
#include "../header/tab-history.h"
#include "../header/graph-database.h"
#include "../header/global-history.h"
#include "../header/warna.h"

typedef struct PageNode {
    char url[MAX_URL];
    struct PageNode *next;
} PageNode;

typedef struct {
    PageNode *head;
    int size;
} PageList;

/*
I.S. : PL sembarang
F.S. : PL terinisialisasi sebagai PageList kosong dengan head = NULL dan size = 0
*/
void initPageList(PageList *PL);

/*
I.S. : PL terdefinisi, url terdefinisi
F.S. : Node baru berisi url ditambahkan ke akhir PL, size bertambah 1
*/
void appendPage(PageList *PL, const char *url);

/*
I.S. : PL terdefinisi
F.S. : Menampilkan seluruh daftar halaman (url) di PL ke layar
*/
void displayPageList(PageList *PL);

/*
I.S. : PL terdefinisi
F.S. : Semua node pada PL didealokasikan dari memori, PL kosong
*/
void freePageList(PageList *PL);

/*
I.S. : W terdefinisi, url terdefinisi
F.S. : Mengembalikan indeks halaman di W jika url ditemukan, -1 jika tidak
*/
int searchDatabase(WebDatabase W, char *url);

/*
I.S. : W, C, dan G terdefinisi, url terdefinisi
F.S. : Menampilkan isi konten url, memuatnya dari cache (atau database jika belum di-cache)
*/
boolean openPage(WebDatabase W, CacheMap *C, WebGraph *G, GlobalHistory *H, char *url);

/*
I.S. : Sembarang
F.S. : Menampilkan halaman awal (homepage) GNOME BROWSER
*/
void homePage();

#endif
