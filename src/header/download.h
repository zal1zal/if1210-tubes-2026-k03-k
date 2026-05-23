#ifndef DOWNLOAD_H
#define DOWNLOAD_H

#include <stdio.h>
#include <string.h>
#include "../header/boolean.h"
#include "../header/warna.h"
#include "../header/database.h"
#include "../header/open-page.h"

#define DOWNLOAD_MAX_AMOUNT 5
#define IDX_UNDEF -1

typedef struct {
    char url[100];
    int tick;
} DownloadInfo;

typedef struct {
    DownloadInfo buffer[DOWNLOAD_MAX_AMOUNT];
    int head;
    int tail;
} DownloadQueue;

/*
I.S. : Q sembarang
F.S. : Q terdefinisi sebagai Queue kosong dengan head = IDX_UNDEF dan tail = IDX_UNDEF
*/
void CreateQueueEmpty(DownloadQueue *Q);

/*
I.S. : Q terdefinisi
F.S. : Mengembalikan true jika Q kosong, false sebaliknya
*/
boolean IsQueueEmpty(DownloadQueue Q);

/*
I.S. : Q terdefinisi
F.S. : Mengembalikan true jika Q penuh, false sebaliknya
*/
boolean IsQueueFull(DownloadQueue Q);

/*
I.S. : Q terdefinisi
F.S. : Mengembalikan jumlah elemen aktif di Q
*/
int QueueLength(DownloadQueue Q);

/*
I.S. : Q terdefinisi, url dan tick terdefinisi
F.S. : Memasukkan unduhan baru (url, tick) ke ekor Q jika Q tidak penuh
*/
void enqueue(DownloadQueue *Q, char* url, int tick);

/*
I.S. : Q terdefinisi dan tidak kosong
F.S. : Mengeluarkan unduhan terdepan dari Q dan menyimpannya di val
*/
void dequeue(DownloadQueue *Q, DownloadInfo *val);

/*
I.S. : Q dan DB terdefinisi, url terdefinisi
F.S. : Menambahkan url ke dalam antrean download Q jika valid dan terdaftar di DB
*/
void command_download(char* url, DownloadQueue *Q, WebDatabase DB);

/*
I.S. : Q terdefinisi
F.S. : Mengurangi sisa tick unduhan terdepan, menyelesaikan unduhan jika tick mencapai 0
*/
void command_tick(DownloadQueue *Q);

#endif