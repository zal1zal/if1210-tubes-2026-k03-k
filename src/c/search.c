#include <stdio.h>
#include <string.h>

#include "../header/search.h"

void bubbleSortURL(WebDatabase *W) {
    int i, pass;
    WebPage temp;
    boolean swapped;

    if (W->nEff > 1) {
        pass = 0;
        swapped = true;
        while ((pass < W->nEff - 1) && swapped) {
            swapped = false;
            for (i = 0; i < (W->nEff - 1 - pass); i++) {
                if (strcmp(W->data[i].url, W->data[i+1].url) > 0) {
                    temp = W->data[i];
                    W->data[i] = W->data[i+1];
                    W->data[i+1] = temp;
                    swapped = true;
                }
            }
            pass++;
        }
    }
}

void searching(WebDatabase W, char *query) {
    int i, len;
    boolean found;

    if (W.nEff == 0) {
        printf("Database kosong\n");
    } else {
        bubbleSortURL(&W);
        
        len = strlen(query);
        found = false;
        i = 0;

        printf("Search result(s) for \"%s\":\n", query);

        while (i < W.nEff) {
            if (strncmp(W.data[i].url, query, len) == 0) {
                printf("- %s\n", W.data[i].url);
                found = true;
            }
            i++;
        }
        if (!found) {
            printf("Tidak ditemukan\n");
        }
    }
}