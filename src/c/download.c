#include <stdio.h>
#include "../header/download.h"


void CreateQueueEmpty(DownloadQueue *Q) {
    Q->head = IDX_UNDEF; Q->tail = IDX_UNDEF;
}

boolean IsQueueEmpty(DownloadQueue Q) {
    return (Q.head == IDX_UNDEF && Q.tail == IDX_UNDEF);
}

boolean IsQueueFull(DownloadQueue Q) {
    return (Q.head == (Q.tail + 1) % DOWNLOAD_MAX_AMOUNT);
}

int QueueLength(DownloadQueue Q) {
    if (IsQueueEmpty(Q)) return 0;
    if (Q.tail >= Q.head) return Q.tail - Q.head + 1;
    return DOWNLOAD_MAX_AMOUNT - Q.head + Q.tail + 1;
}

void enqueue(DownloadQueue *Q, char* url, int tick) {
    if (IsQueueEmpty(*Q)) Q->head = 0;
    Q->tail = (Q->tail + 1) % DOWNLOAD_MAX_AMOUNT;
    strcpy(Q->buffer[Q->tail].url, url);
    Q->buffer[Q->tail].tick = tick;
}

void dequeue(DownloadQueue *Q, DownloadInfo *val) {
    *val = Q->buffer[Q->head];
    if (Q->head == Q->tail) CreateQueueEmpty(Q);
    else Q->head = (Q->head + 1) % DOWNLOAD_MAX_AMOUNT;
}

void command_download(char* url, DownloadQueue *Q, WebDatabase DB) {
    if (!isValidURL(url)) {
        printf(RED "URL tidak memenuhi aturan Regex!\n" RESET);
        return;
    }
    if (searchDatabase(DB, url) == -1) {
        printf(RED "Download gagal, halaman tidak ditemukan.\n" RESET);
        return;
    }
    if (IsQueueFull(*Q)) {
        printf(RED "Download tidak diterima, antrian sudah penuh.\n" RESET);
        return;
    }

    int n = (strlen(url) / 5) + 2;
    if (strlen(url) % 5 != 0) {
        n += 1; 
    }

    if (IsQueueEmpty(*Q)) {
        enqueue(Q, url, n);
        printf(MAGENTA "Download %s (%d ticks)\n" RESET, url, n);
    } else {
        int pending = 0, i = Q->head;
        while (i != Q->tail) {
            pending += Q->buffer[i].tick;
            i = (i + 1) % DOWNLOAD_MAX_AMOUNT;
        }
        pending += Q->buffer[Q->tail].tick;

        enqueue(Q, url, n);
        printf(YELLOW "Download %s (%d ticks) -> antrian no %d, %d ticks masih tertunda dari antrian sebelumnya\n" RESET, 
               url, n, QueueLength(*Q), pending);
    }
}

void command_tick(DownloadQueue *Q) {
    if (IsQueueEmpty(*Q)) {
        printf(GRAY "Antrian download saat ini kosong.\n" RESET);
        return;
    }

    Q->buffer[Q->head].tick -= 1;

    if (Q->buffer[Q->head].tick == 0) {
        DownloadInfo info;
        dequeue(Q, &info);
        printf(GREEN "%s selesai terdownload!\n" RESET, info.url);
        
        if (!IsQueueEmpty(*Q)) {
            printf(YELLOW "Lanjut downloading %s... (%d ticks tersisa)\n" RESET , 
                   Q->buffer[Q->head].url, Q->buffer[Q->head].tick);
        }
    } else {
        printf(YELLOW "Downloading %s... (%d ticks tersisa)\n" RESET, 
               Q->buffer[Q->head].url, Q->buffer[Q->head].tick);
    }
}