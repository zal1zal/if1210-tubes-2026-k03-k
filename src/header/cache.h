#ifndef CACHE_H
#define CACHE_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../header/database.h"
#include "../header/warna.h"

#define CACHE_MAX_AMOUNT 10

typedef struct CacheNode {
    char key[MAX_URL];
    char value[MAX_CONTENT];
    int accessId;
    struct CacheNode *next;
} CacheNode;

typedef struct {
    CacheNode *amounts[CACHE_MAX_AMOUNT];
    int size;
    int nextAccessId;
} CacheMap;

/*
I.S. : key terdefinisi
F.S. : Mengembalikan indeks hash untuk key tersebut
*/
int hashUrl(char *key);

/*
I.S. : C sembarang
F.S. : C terinisialisasi sebagai CacheMap kosong dengan size = 0
*/
void createCache(CacheMap *C);

/*
I.S. : C terdefinisi, url terdefinisi
F.S. : Mengembalikan pointer ke konten cache jika ditemukan, NULL jika tidak ada
*/
char* findCache(CacheMap *C, char *url);

/*
I.S. : C, url, dan content terdefinisi
F.S. : Menambahkan cache baru ke dalam C, menghapus cache terlama (Least Recently Used) jika kapasitas penuh
*/
void addCache(CacheMap *C, char *url, char *content);

/*
I.S. : C terdefinisi, url terdefinisi
F.S. : Menghapus cache dengan url tertentu dari C jika ditemukan
*/
void  deleteCache(CacheMap *C, char *url);

#endif