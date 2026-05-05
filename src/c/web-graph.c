#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "../header/web-graph.h"


void displayLinkedPages(WebGraph G, int currentId) {
    int j;
    int count = 1;
    printf("Linked pages:\n");
    
    for (j = 0; j < MAX_WEB_PAGES; j++) {
        if (G.edges[currentId - 1][j]) {
            if (strlen(G.nodes[j].url) > 0) {
                printf("[%d] %s\n", count, G.nodes[j].url);
                count++;
            }
        }
    }
    
    if (count == 1) {
        printf("(Tidak ada tautan)\n");
    }
}

int getLinkedPageId(WebGraph G, int currentId, int sequenceNum) {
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

void openLinkedPage(WebDatabase *DB, CacheMap *C, WebGraph *G, int seq) {
    if (G->activeNodeId == -1) {
        printf("ERROR: COMMAND HANYA DAPAT DIGUNAKAN SAAT HALAMAN WEB TERBUKA!\n");
        return;
    }
    int targetId = getLinkedPageId(*G, G->activeNodeId, seq);

    if (targetId != -1) {
        char *targetUrl = G->nodes[targetId - 1].url;       
        openPage(*DB, C, G, targetUrl); 
    }
    else {
        printf("ERROR: HALAMAN TIDAK MEMILIKI TAUTAN TERSEBUT!\n");
    }
}