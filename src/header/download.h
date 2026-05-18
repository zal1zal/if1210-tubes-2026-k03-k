#ifndef DOWNLOAD_H
#define DOWNLOAD_H

#include <stdio.h>
#include <string.h>
#include "../header/boolean.h"
#include "../header/warna.h"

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

void CreateQueueEmpty(DownloadQueue *Q);
boolean IsQueueEmpty(DownloadQueue Q);
boolean IsQueueFull(DownloadQueue Q);
int QueueLength(DownloadQueue Q);
void enqueue(DownloadQueue *Q, char* url, int tick);
void dequeue(DownloadQueue *Q, DownloadInfo *val);

void command_download(char* url, DownloadQueue *Q);
void command_tick(DownloadQueue *Q);

#endif