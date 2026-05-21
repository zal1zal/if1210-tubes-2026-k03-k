#include <stdio.h>
#include <string.h>
#include <time.h>
#include "../header/global-history.h"
#include "../header/warna.h"

int findHistoryIndex(GlobalHistory *H, const char *url) {
    for (int i = 0; i < H->count; i++) {
        if (strcmp(H->entries[i].url, url) == 0) {
            return i;
        }
    }
    return -1;
}

void moveHistoryEntryToFront(GlobalHistory *H, int idx) {
    GlobalHistoryEntry temp = H->entries[idx];
    for (int i = idx; i > 0; i--) {
        H->entries[i] = H->entries[i - 1];
    }
    H->entries[0] = temp;
}

void setCurrentTimestamp(char *dest, int size) {
    time_t now = time(NULL);
    struct tm *local = localtime(&now);

    if (local != NULL) {
        strftime(dest, size, "%H:%M", local);
    } else {
        strncpy(dest, "unknown", size - 1);
        dest[size - 1] = '\0';
    }
}

void initGlobalHistory(GlobalHistory *H) {
    H->count = 0;
    H->accessCounter = 0;
}

void recordGlobalHistory(GlobalHistory *H, const char *url) {
    if (H == NULL || url == NULL || url[0] == '\0') {
        return;
    }

    H->accessCounter++;

    int idx = findHistoryIndex(H, url);
    if (idx != -1) {
        H->entries[idx].lastAccessOrder = H->accessCounter;
        moveHistoryEntryToFront(H, idx);
        return;
    }

    if (H->count < HISTORY_MAX_AMOUNT) {
        H->count++;
    }

    for (int i = H->count - 1; i > 0; i--) {
        H->entries[i] = H->entries[i - 1];
    }

    strncpy(H->entries[0].url, url, MAX_URL - 1);
    H->entries[0].url[MAX_URL - 1] = '\0';
    H->entries[0].lastAccessOrder = H->accessCounter;
    setCurrentTimestamp(H->entries[0].lastAccessTime, HISTORY_TIME_MAX);
}

void displayGlobalHistory(GlobalHistory H) {
    if (H.count == 0) {
        printf(GRAY "Riwayat kosong, belum ada halaman yang pernah dibuka.\n" RESET);
        return;
    }

    printf(GREEN "Riwayat halaman yang pernah dikunjungi:\n" RESET);
    for (int i = 0; i < H.count; i++) {
        printf("[%d] %s (%s)\n", i + 1, H.entries[i].url, H.entries[i].lastAccessTime);
    }
}