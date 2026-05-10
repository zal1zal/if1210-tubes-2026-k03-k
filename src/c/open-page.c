#include <stdio.h>
#include <string.h>

#include "../header/open-page.h"

int searchDatabase(WebDatabase W, char *url) {
    int i;
    for (i = 0; i < W.nEff; i++) {
        if (strcmp(W.data[i].url, url) == 0) {
            return i;
        }
    }
    return -1;
}


void openPage(WebDatabase W, CacheMap *C, WebGraph *G, char *url) {
    int cacheIdx = findCache(C, url);
    int dbIdx = searchDatabase(W, url);
    
    if (cacheIdx != -1) {
        printf("[Status: Cache-Hit] Mengambil data dari cache...\n");
        printf("\nURL: %s\n", url);
        printf("----------------------------------\n");
        printf("%s\n", C->buffer[cacheIdx].content);
        printf("----------------------------------\n");

        if (dbIdx != -1) {
            G->activeNodeId = W.data[dbIdx].id;
            displayLinkedPages(*G, W.data[dbIdx].id);
        }
    } 
    else {
        if (dbIdx != -1) {
            printf("[Status: Cache-Miss] Mengambil data dari database...\n");
            printf("\nURL: %s\n", url);
            printf("----------------------------------\n");
            printf("%s\n", W.data[dbIdx].content);
            printf("----------------------------------\n");

            addCache(C, W.data[dbIdx].url, W.data[dbIdx].content);

            G->activeNodeId = W.data[dbIdx].id;
            displayLinkedPages(*G, W.data[dbIdx].id);
        } 
        else {
            printf("404 Not Found! Halaman tidak ditemukan.\n");
        }
    }
}