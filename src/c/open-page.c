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
    
    if (cacheIdx != -1) {
        printf("[Status: Cache-Hit] Mengambil data dari cache...\n");
        printf("\nURL: %s\n", url);
        printf("----------------------------------\n");
        printf("%s\n", C->buffer[cacheIdx].content);
        printf("----------------------------------\n");

        // Cari ID halaman di database untuk menampilkan linked pages dari Graph
        int dbIdx = searchDatabase(W, url);
        if (dbIdx != -1) {
            G->activeNodeId = W.data[dbIdx].id;
            displayLinkedPages(*G, W.data[dbIdx].id); // Integrasi F09
        }
    } 
    else {
        // 2. Cache-Miss: Cari di Database Utama
        int dbIdx = searchDatabase(W, url);

        if (dbIdx != -1) {
            printf("[Status: Cache-Miss] Mengambil data dari database...\n");
            printf("\nURL: %s\n", url);
            printf("----------------------------------\n");
            printf("%s\n", W.data[dbIdx].content);
            printf("----------------------------------\n");

            // Simpan ke Cache untuk akses berikutnya (F04)
            addCache(C, W.data[dbIdx].url, W.data[dbIdx].content);

            // Tampilkan Linked Pages menggunakan ADT Graph (F09)
            G->activeNodeId = W.data[dbIdx].id;
            displayLinkedPages(*G, W.data[dbIdx].id);
        } 
        else {
            // Kasus 3: URL tidak terdaftar
            printf("404 Not Found! Halaman tidak ditemukan.\n");
        }
    }
}