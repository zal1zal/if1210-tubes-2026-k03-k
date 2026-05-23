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
    int pageIndex = targetId - 1;
    if (pageIndex < 0 || pageIndex >= MAX_WEB_PAGES) return;
    for (int i = 0; i < MAX_WEB_PAGES; i++) {
        G->edges[pageIndex][i] = false;
        G->edges[i][pageIndex] = false;
    }
}

void readContentInput(char *content, PageManager *PM) {
    while (true) {
        printf(LGREEN ">>> " RESET);
        if (fgets(PM->tempWord, MAX_CONTENT, stdin) == NULL) break;
        PM->tempWord[strcspn(PM->tempWord, "\n")] = 0;
        char *trimmedLine = PM->tempWord;
        while (*trimmedLine == ' ') trimmedLine++;
        if (strcmp(trimmedLine, ".") == 0) break;
        if (strlen(content) + strlen(trimmedLine) + 2 < MAX_CONTENT) {
            strcat(content, trimmedLine);
            strcat(content, "\n");
        }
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
        printf("Sudah terdapat halaman dengan url %s. Gunakan url lain yang belum terdaftar!\n", url);
        return;
    }

    int pageId = getMaxId(DB) + 1;
    clearGraphEdges(G, pageId);
    PM->tempPage.id = pageId;
    strncpy(PM->tempPage.url, url, MAX_URL - 1);
    strcpy(PM->tempPage.content, "");

    printf("Masukkan konten (Akhiri dengan titik '.' di baris baru):\n");
    readContentInput(PM->tempPage.content, PM);

    DB->data[DB->nEff] = PM->tempPage;
    DB->nEff++;
    G->nodes[pageId - 1] = PM->tempPage;
    G->nodeCount++;

    printf("Masukkan linked pages (Ketik 'DONE' jika sudah selesai):\n");
    while (true) {
        printf(LGREEN ">>> " RESET);
        if (fgets(PM->targetUrl, MAX_URL, stdin) == NULL) break;
        PM->targetUrl[strcspn(PM->targetUrl, "\n")] = 0;
        char *targetUrl = PM->targetUrl;
        while (*targetUrl == ' ') targetUrl++;

        if (strcmp(targetUrl, "DONE") == 0) break;
        if (strlen(targetUrl) == 0) continue;

        if (!isValidURL(targetUrl)) {
            printf("URL tidak sesuai dengan aturan regex!\n");
            continue;
        }

        int targetIdx = findPageIdx(DB, targetUrl);
        if (targetIdx != -1) {
            addEdge(G, pageId, DB->data[targetIdx].id);
        } else {
            printf("URL tidak ditemukan!\n");
        }
    }
    printf("Halaman %s berhasil ditambahkan!\n", url);
}

void editPage(WebDatabase *DB, WebGraph *G, CacheMap *C, PageManager *PM, char *url) {
    if (!isValidURL(url)) {
        printf("URL tidak sesuai dengan aturan regex!\n");
        return;
    }
    int pageIndex = findPageIdx(DB, url);
    if (pageIndex == -1) {
        printf("Tidak ada halaman dengan url %s!\n", url);
        return;
    }

    char *cachedContent = findCache(C, url);
    if (cachedContent != NULL) {
        printf(GREEN "[Status: Cache-Hit] Mengambil data dari cache...\n" RESET);
    } else {
        printf(RED "[Status: Cache-Miss] Mengambil data dari database...\n" RESET);
    }

    printf("\nKonten saat ini:\n%s\n\n", DB->data[pageIndex].content);
    displayLinkedPages(*G, DB->data[pageIndex].id);
    printf("\n");

    printf("Masukkan konten baru (akhiri dengan '.' atau ketik '.' saja jika tidak ingin mengubah konten):\n");
    printf(LGREEN ">>> " RESET);

    if (fgets(PM->tempWord, MAX_CONTENT, stdin)) {
        PM->tempWord[strcspn(PM->tempWord, "\n")] = 0;
        char *trimmedLine = PM->tempWord;
        while (*trimmedLine == ' ') trimmedLine++;

        if (strcmp(trimmedLine, ".") != 0) {
            strcpy(DB->data[pageIndex].content, "");
            if (strlen(DB->data[pageIndex].content) + strlen(trimmedLine) + 2 < MAX_CONTENT) {
                strcat(DB->data[pageIndex].content, trimmedLine);
                strcat(DB->data[pageIndex].content, "\n");
            }
            readContentInput(DB->data[pageIndex].content, PM);
        }
    }

    printf("Masukkan linked pages baru (Ketik 'DONE' jika sudah selesai, atau ketik 'SKIP' jika tidak ingin mengubah linked pages):\n");
    
    printf(LGREEN ">>> " RESET);
    if (fgets(PM->targetUrl, MAX_URL, stdin)) {
        PM->targetUrl[strcspn(PM->targetUrl, "\n")] = 0;
        char *targetUrl = PM->targetUrl;
        while (*targetUrl == ' ') targetUrl++;

        if (strcmp(targetUrl, "SKIP") != 0) {
            int pageId = DB->data[pageIndex].id;
            for (int i = 0; i < MAX_WEB_PAGES; i++) G->edges[pageId - 1][i] = false;

            while (strcmp(targetUrl, "DONE") != 0) {
                if (strcmp(targetUrl, "SKIP") == 0) break;
                if (strlen(targetUrl) > 0) {
                    if (!isValidURL(targetUrl)) {
                        printf("URL tidak sesuai dengan aturan regex!\n");
                    } else {
                        int targetIdx = findPageIdx(DB, targetUrl);
                        if (targetIdx != -1) {
                            addEdge(G, pageId, DB->data[targetIdx].id);
                        } else {
                            printf("URL tidak ditemukan!\n");
                        }
                    }
                }

                printf(LGREEN ">>> " RESET);
                if (fgets(PM->targetUrl, MAX_URL, stdin) == NULL) break;
                PM->targetUrl[strcspn(PM->targetUrl, "\n")] = 0;
                targetUrl = PM->targetUrl;
                while (*targetUrl == ' ') targetUrl++;
            }
        }
    }

    G->nodes[DB->data[pageIndex].id - 1] = DB->data[pageIndex];
    deleteCache(C, url);
    printf("Halaman %s berhasil diperbarui!\n", url);
}

void deletePage(WebDatabase *DB, WebGraph *G, CacheMap *C, char *url) {
    if (!isValidURL(url)) {
        printf("URL tidak sesuai dengan aturan regex!\n");
        return;
    }
    int pageIndex = findPageIdx(DB, url);
    if (pageIndex == -1) {
        printf("Tidak ada halaman dengan url %s!\n", url);
        return;
    }

    int pageId = DB->data[pageIndex].id;
    deleteCache(C, url);
    printf("Membersihkan relasi linked pages...\n\n");
    clearGraphEdges(G, pageId);

    G->nodes[pageId - 1].id = 0;
    strcpy(G->nodes[pageId - 1].url, "");
    strcpy(G->nodes[pageId - 1].content, "");
    G->nodeCount--;

    for (int i = pageIndex; i < DB->nEff - 1; i++) {
        DB->data[i] = DB->data[i + 1];
    }
    DB->nEff--;

    printf("Halaman %s berhasil dihapus!\n", url);
}