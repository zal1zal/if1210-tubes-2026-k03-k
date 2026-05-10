#include <stdio.h>

#include "../header/cache.h"

void createCache(CacheMap *C) {
    C->Size = 0;
}

int findCache(CacheMap *C, char *url) {
    int i;
    for (i = 0; i < C->Size; i++) {
        if (strcmp(C->buffer[i].url, url) == 0) {
            updateRecent(C, i);
            return C->Size - 1;
        }
    }
    return -1;
}

void addCache(CacheMap *C, char *url, char *content) {
    if (C->Size == CACHE_MAX_AMOUNT) {
        shiftLeft(C, 0);
    }
    strcpy(C->buffer[C->Size].url, url);
    strcpy(C->buffer[C->Size].content, content);
    C->Size++;
}

void deleteCache(CacheMap *C, char *url) {
    int targetIdx = -1;

    for (int i = 0; i < C->Size; i++) {
        if (strcmp(C->buffer[i].url, url) == 0) {
            targetIdx = i;
            break;
        }
    }

    if (targetIdx != -1) {
        for (int i = targetIdx; i < C->Size - 1; i++) {
            C->buffer[i] = C->buffer[i + 1];
        }
        C->Size--;
        printf("[Status: Cache-Hit] URL ditemukan di cache dan telah dibersihkan.\n");
    }
}



void shiftLeft(CacheMap *C, int startIdx) {
    int i;
    for (i = startIdx; i < C->Size - 1; i++) {
        C->buffer[i] = C->buffer[i + 1];
    }
    C->Size--;
}

void updateRecent(CacheMap *C, int idx) {
    CacheEntry temp = C->buffer[idx];
    shiftLeft(C, idx);
    C->buffer[C->Size] = temp;
    C->Size++;
}
