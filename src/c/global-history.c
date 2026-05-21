#include <stdio.h>
#include <string.h>
#include "../header/global-history.h"
#include "../header/warna.h"

static int findHistoryIndex(GlobalHistory *H, const char *url) {
    for (int i = 0; i < H->count; i++) {
        if (strcmp(H->entries[i].url, url) == 0) {
            return i;
        }
    }
    return -1;
}

static void moveHistoryEntryToFront(GlobalHistory *H, int idx) {
    GlobalHistoryEntry temp = H->entries[idx];
    for (int i = idx; i > 0; i--) {
        H->entries[i] = H->entries[i - 1];
    }
    H->entries[0] = temp;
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
        H->entries[idx].lastAccessTime = H->accessCounter;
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
    H->entries[0].lastAccessTime = H->accessCounter;
}

void displayGlobalHistory(GlobalHistory H) {
    if (H.count == 0) {
        printf(GRAY "Riwayat kosong, belum ada halaman yang pernah dibuka.\n" RESET);
        return;
    }

    printf(GREEN "Global History:\n" RESET);
    for (int i = 0; i < H.count; i++) {
        printf("[%d] %s\n", i + 1, H.entries[i].url);
    }
}
