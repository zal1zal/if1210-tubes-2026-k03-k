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

void openPage(WebDatabase W, char *url) {
    int dbIdx = searchDatabase(W, url);
    if (dbIdx != -1) {
        printf("[Status: Cache-Miss] Mengambil data dari database...\n");
        printf("\nURL: %s\n", url);
        printf("----------------------------------\n");
        printf("%s\n", W.data[dbIdx].content);
        printf("----------------------------------\n");

    } 
    else {
        printf("404 Not Found! Halaman tidak ditemukan.\n");
    }
}
