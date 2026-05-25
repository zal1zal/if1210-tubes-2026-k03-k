#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "../header/web-graph.h"
#include "../header/back-forward.h"


void displayLinkedPages(WebGraph G, int currentId) {
    int j;
    int count = 1;
    printf(BLUE "Linked pages:\n" RESET);
    
    for (j = 0; j < MAX_WEB_PAGES; j++) {
        if (G.edges[currentId - 1][j]) {
            if (strlen(G.nodes[j].url) > 0) {
                printf("[%d] %s\n", count, G.nodes[j].url);
                count++;
            }
        }
    }
    
    if (count == 1) {
        printf(GRAY "(Tidak ada tautan)\n" RESET);
    }
}

int getLinkedId(WebGraph G, int currentId, int sequenceNum) {
    int j;
    int count = 1;
    for (j = 0; j < MAX_WEB_PAGES; j++) {
        if (G.edges[currentId - 1][j]) {
            if (count == sequenceNum) {
                return j + 1;
            }
            count++;
        }
    }
    return -1;
}

void openLinkedPage(WebDatabase *DB, CacheMap *C, WebGraph *G, GlobalHistory *H, HistoryStack *backStack, HistoryStack *forwardStack, char *currentURL, char *str) {
    if (G->activeNodeId == -1) {
        printf(RED "ERROR: COMMAND HANYA DAPAT DIGUNAKAN SAAT HALAMAN WEB TERBUKA!\n" RESET);
        return;
    }

    boolean valid = true;
    int len = strlen(str);
    if (len == 0 || len > 6) valid = false;
    for (int i = 0; i < len; i++) {
        if (str[i] < '0' || str[i] > '9') {
            valid = false;
            break;
        }
    }
    
    int seq = -1;
    if (valid) {
        long long val = atoll(str);
        if (val <= 0 || val > 999999) valid = false;
        else seq = (int)val;
    }

    if (!valid) {
        printf(RED "ERROR: Masukan tidak valid\n" RESET);
        return;
    }

    int targetId = getLinkedId(*G, G->activeNodeId, seq);

    if (targetId != -1) {
        char *targetUrl = G->nodes[targetId - 1].url;       
        historyOpen(backStack, forwardStack, currentURL, targetUrl, *DB, C, G, H); 
    }
    else {
        printf(RED "ERROR: HALAMAN TIDAK MEMILIKI TAUTAN TERSEBUT!\n" RESET);
    }
}
