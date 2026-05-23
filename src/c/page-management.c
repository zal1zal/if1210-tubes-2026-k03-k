#include "../header/page-management.h"
#include <stdio.h>
#include <string.h>

int findPageIdx(WebDatabase *DB, const char *url) {
    for (int i = 0; i < DB->nEff; i++) {
        if (strcmp(DB->data[i].url, url) == 0) return i;
    }
    return -1;
}

int getMaxId(WebDatabase *DB) {
    int max = 0;
    for (int i = 0; i < DB->nEff; i++) {
        if (DB->data[i].id > max) max = DB->data[i].id;
    }
    return max;
}

void clearGraphEdges(WebGraph *G, int targetId) {
    int idx = targetId - 1;
    if (idx < 0 || idx >= MAX_WEB_PAGES) return;
    for (int i = 0; i < MAX_WEB_PAGES; i++) {
        G->edges[idx][i] = false;
        G->edges[i][idx] = false;
    }
}

void addPage(WebDatabase *DB, WebGraph *G, PageManager *PM, char *url) {
    if (!isValidURL(url)) {
        printf("URL tidak sesuai dengan aturan regex!\n");
        return;
    }
    if (DB->nEff >= MAX_WEB_PAGES) {
        printf(RED "Database penuh!\n" RESET);
        return;
    }
    if (findPageIdx(DB, url) != -1) {
        printf("URL '%s' sudah ada!\n", url);
        return;
    }

    int newId = getMaxId(DB) + 1;
    PM->tempPage.id = newId;
    strncpy(PM->tempPage.url, url, MAX_URL - 1);
    PM->tempPage.content[0] = '\0';

    printf(BLUE "Masukkan konten (akhiri dengan kata '.' saja):\n" RESET);
    while (scanf("%s", PM->tempWord) && strcmp(PM->tempWord, ".") != 0) {
        if (strlen(PM->tempPage.content) + strlen(PM->tempWord) + 2 < MAX_CONTENT) {
            strcat(PM->tempPage.content, PM->tempWord);
            strcat(PM->tempPage.content, " ");
        }
    }
    while (getchar() != '\n');

    DB->data[DB->nEff] = PM->tempPage;
    DB->nEff++;
    G->nodes[newId - 1] = PM->tempPage;
    G->nodeCount++;

    printf(BLUE "Masukkan linked pages (Ketik 'DONE' atau 'SKIP'):\n" RESET);
    while (scanf("%s", PM->targetUrl) && strcmp(PM->targetUrl, "DONE") != 0) {
        if (strcmp(PM->targetUrl, "SKIP") == 0) break;

        if (!isValidURL(PM->targetUrl)) {
            printf("URL tidak sesuai dengan aturan regex!\n");
            continue;
        }

        int tIdx = findPageIdx(DB, PM->targetUrl);
        int linkedId;

        if (tIdx != -1) {
            linkedId = DB->data[tIdx].id;
        } else {
            if (DB->nEff >= MAX_WEB_PAGES) {
                printf(RED "Database penuh! Gagal menambah '%s'.\n" RESET, PM->targetUrl);
                continue;
            }
            
            linkedId = getMaxId(DB) + 1;
            PM->tempPage.id = linkedId;
            strncpy(PM->tempPage.url, PM->targetUrl, MAX_URL - 1);
            PM->tempPage.content[0] = '\0';

            DB->data[DB->nEff++] = PM->tempPage;
            G->nodes[linkedId - 1] = PM->tempPage;
            G->nodeCount++;
            printf("Halaman '%s' otomatis ditambahkan (ID %d)!\n", PM->targetUrl, linkedId);
        }
        addEdge(G, newId, linkedId);
    }
    while (getchar() != '\n');
    printf("Halaman '%s' berhasil ditambahkan!\n", url);
}

void editPage(WebDatabase *DB, WebGraph *G, CacheMap *C, PageManager *PM, char *url) {
    if (!isValidURL(url)) {
        printf("URL tidak sesuai dengan aturan regex!\n");
        return;
    }
    int idx = findPageIdx(DB, url);
    if (idx == -1) {
        printf("Halaman '%s' tidak ditemukan!\n", url);
        return;
    }

    printf("Konten lama: %s\n", DB->data[idx].content);
    printf("Masukkan konten baru (akhiri dengan kata '.' saja):\n");

    DB->data[idx].content[0] = '\0';
    while (scanf("%s", PM->tempWord) && strcmp(PM->tempWord, ".") != 0) {
        if (strlen(DB->data[idx].content) + strlen(PM->tempWord) + 2 < MAX_CONTENT) {
            strcat(DB->data[idx].content, PM->tempWord);
            strcat(DB->data[idx].content, " ");
        }
    }
    while (getchar() != '\n');

    G->nodes[DB->data[idx].id - 1] = DB->data[idx];
    deleteCache(C, url);
    printf("Halaman '%s' berhasil diperbarui!\n", url);
}

void deletePage(WebDatabase *DB, WebGraph *G, CacheMap *C, char *url) {
    if (!isValidURL(url)) {
        printf("URL tidak sesuai dengan aturan regex!\n");
        return;
    }
    int idx = findPageIdx(DB, url);
    if (idx == -1) {
        printf("Halaman '%s' tidak ditemukan!\n", url);
        return;
    }

    int targetId = DB->data[idx].id;
    deleteCache(C, url);
    clearGraphEdges(G, targetId);

    G->nodes[targetId - 1].id = 0;
    G->nodes[targetId - 1].url[0] = '\0';
    G->nodes[targetId - 1].content[0] = '\0';
    G->nodeCount--;

    for (int i = idx; i < DB->nEff - 1; i++) {
        DB->data[i] = DB->data[i + 1];
    }
    DB->nEff--;

    printf("Halaman '%s' berhasil dihapus!\n", url);
}