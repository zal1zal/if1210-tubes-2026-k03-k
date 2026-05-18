#ifndef OPENPAGE_H
#define OPENPAGE_H

#include <stdlib.h>
#include "../header/database.h"
#include "../header/cache.h"
#include "../header/web-graph.h"
#include "../header/warna.h"

/* ============================================================
 * ADT Linked List: PageList
 * Menyimpan daftar URL halaman yang terhubung (linked pages)
 * dari sebuah halaman web yang sedang dibuka.
 *
 * Operasi:
 *   initPageList   — konstruktor (kosong)
 *   appendPage     — tambah node di ekor (tail)
 *   displayPageList — cetak seluruh isi list
 *   freePageList   — destruktor, bebaskan semua node
 * ============================================================ */
typedef struct PageNode {
    char url[MAX_URL];
    struct PageNode *next;
} PageNode;

typedef struct {
    PageNode *head;
    int size;
} PageList;

void initPageList(PageList *PL);
void appendPage(PageList *PL, const char *url);
void displayPageList(PageList *PL);
void freePageList(PageList *PL);

int  searchDatabase(WebDatabase W, char *url);
void openPage(WebDatabase W, CacheMap *C, WebGraph *G, char *url);

#endif