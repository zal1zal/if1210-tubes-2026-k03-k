#ifndef DISCOVERY_H
#define DISCOVERY_H

#include <stdio.h>
#include "../header/boolean.h"
#include "../header/database.h"
#include "../header/warna.h"

typedef struct {
    int elements[MAX_WEB_PAGES];
    int count;
} DiscoverSet;

typedef struct {
    int a;
    int c;
    int m;
    int x;
} LCG;

/*
I.S. : S sembarang
F.S. : S terdefinisi sebagai Set kosong
*/
void CreateSetEmpty(DiscoverSet *S);

/*
I.S. : S terdefinisi
F.S. : Mengembalikan true jika S penuh, false sebaliknya
*/
boolean IsSetFull(DiscoverSet S);

/*
I.S. : S terdefinisi, el sembarang
F.S. : Mengembalikan true jika el adalah anggota S, false sebaliknya
*/
boolean IsMember(DiscoverSet S, int el);

/*
I.S. : S terdefinisi, el sembarang
F.S. : el ditambahkan sebagai anggota S jika belum ada dan S tidak penuh
*/
void AddSet(DiscoverSet *S, int el);


/*
I.S. : L sembarang
F.S. : Parameter LCG L diinisialisasi dengan nilai awal
*/
void initLCG(LCG *L);

/*
I.S. : L terdefinisi
F.S. : Mengembalikan nilai pseudorandom berikutnya dan memperbarui state L
*/
int randomLCG(LCG *L);

/*
I.S. : W dan L terdefinisi
F.S. : Menampilkan daftar halaman web acak dari W menggunakan LCG L
*/
void discover(WebDatabase W, LCG *L);

#endif