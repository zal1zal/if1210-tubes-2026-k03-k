#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "../header/open-page.h"

void initPageList(PageList *PL) {
    PL->head = NULL;
    PL->size = 0;
}


void appendPage(PageList *PL, const char *url) {
    PageNode *newNode = (PageNode*)malloc(sizeof(PageNode));
    if (!newNode) return;
    strncpy(newNode->url, url, MAX_URL - 1);
    newNode->url[MAX_URL - 1] = '\0';
    newNode->next = NULL;

    if (PL->head == NULL) {
        PL->head = newNode;
    } else {
        PageNode *curr = PL->head;
        while (curr->next) curr = curr->next;
        curr->next = newNode;
    }
    PL->size++;
}

void displayPageList(PageList *PL) {
    if (PL->size == 0) {
        printf(GRAY "(Tidak ada tautan)\n" RESET);
        return;
    }
    PageNode *curr = PL->head;
    int count = 1;
    while (curr) {
        printf("[%d] %s\n", count++, curr->url);
        curr = curr->next;
    }
}

void freePageList(PageList *PL) {
    PageNode *curr = PL->head;
    while (curr) {
        PageNode *next = curr->next;
        free(curr);
        curr = next;
    }
    PL->head = NULL;
    PL->size = 0;
}

int searchDatabase(WebDatabase W, char *url) {
    int i;
    for (i = 0; i < W.nEff; i++) {
        if (strcmp(W.data[i].url, url) == 0) {
            return i;
        }
    }
    return -1;
}

boolean openPage(WebDatabase W, CacheMap *C, WebGraph *G, GlobalHistory *H, char *url) {
    if (!isValidURL(url)) {
        printf(RED "URL tidak memenuhi aturan Regex!\n" RESET);
        return false;
    }

    char *cachedContent = findCache(C, url);
    int dbIdx = searchDatabase(W, url);

    if (cachedContent != NULL) {
        printf(GREEN "[Status: Cache-Hit] Mengambil data dari cache...\n" RESET);
        printf("\nURL: %s\n", url);
        printf("----------------------------------\n");
        printf("%s\n", cachedContent);
        printf("----------------------------------\n");
    } else {
        if (dbIdx != -1) {
            printf(RED "[Status: Cache-Miss] Mengambil data dari database...\n" RESET);
            printf("\nURL: %s\n", url);
            printf("----------------------------------\n");
            printf("%s\n", W.data[dbIdx].content);
            printf("----------------------------------\n");
            addCache(C, W.data[dbIdx].url, W.data[dbIdx].content);
        } else {
            printf(RED "404 Not Found! Halaman tidak ditemukan.\n" RESET);
            return false;
        }
    }

    if (dbIdx != -1) {
        if (H != NULL) {
            recordGlobalHistory(H, url);
        }

        G->activeNodeId = W.data[dbIdx].id;
        PageList links;
        initPageList(&links);
        for (int j = 0; j < MAX_WEB_PAGES; j++) {
            if (G->edges[W.data[dbIdx].id - 1][j] && strlen(G->nodes[j].url) > 0) {
                appendPage(&links, G->nodes[j].url);
            }
        }
        printf(BLUE "Linked pages:\n" RESET);
        displayPageList(&links);
        freePageList(&links);
    }
    return true;
}

void homePage(){
    printf(GREEN "--------------------------------------------------\n" RESET);
    printf(GREEN "Selamat Datang di GNOME BROWSER\n" RESET);
    printf(GREEN "--------------------------------------------------\n" RESET);
    printf(BLUE "Silahkan masukkan command, ketik "RESET""YELLOW"'help'"RESET""BLUE" untuk bantuan.\n" RESET);
}
