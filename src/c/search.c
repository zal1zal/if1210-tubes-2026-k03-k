#include <stdio.h>
#include <string.h>

#include "../header/search.h"

char toLowerChar(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c + ('a' - 'A');
    }
    return c;
}

boolean isSubstring(char *source, char *query) {
    while (*source) {
        char *c = source;
        char *q = query;
        while (*c && *q && toLowerChar(*c) == toLowerChar(*q)) {
            c++;
            q++;
        }
        if (!*q) {
            return true;
        }
        source++;
    }
    return *query == '\0';
}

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

int binarySearchURL(WebDatabase *W, char *query) {
    int left = 0, right = W->nEff - 1;
    while (left <= right) {
        int mid = (left + right) / 2;
        int cmp = strcmp(W->data[mid].url, query);
        if (cmp == 0) return mid;
        else if (cmp < 0) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

void search(WebDatabase W, char *query) {
    if (W.nEff == 0) {
        printf(GRAY "Database kosong\n" RESET);
        return;
    }

    bubbleSortURL(&W);

    printf(GREEN "Search result(s) for \"%s\":\n" RESET, query);

    boolean found = false;

    int exactIdx = binarySearchURL(&W, query);
    if (exactIdx != -1) {
        printf(CYAN "[Exact] %s\n" RESET, W.data[exactIdx].url);
        found = true;
    }

    for (int i = 0; i < W.nEff; i++) {
        if (i == exactIdx) continue;
        if (isSubstring(W.data[i].url, query) || isSubstring(W.data[i].content, query)) {
            printf(CYAN "- %s\n" RESET, W.data[i].url);
            found = true;
        }
    }

    if (!found) {
        printf(GRAY "URL Tidak ditemukan\n" RESET);
    }
}