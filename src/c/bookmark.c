#include <stdio.h>
#include <string.h>
#include "../header/bookmark.h"
#include "../header/open-page.h"
#include "../header/warna.h"

int findBookmarkIndex(BookmarkManager *BM, const char *alias) {
    for (int i = 0; i < BM->count; i++) {
        if (strcmp(BM->entries[i].alias, alias) == 0) {
            return i;
        }
    }
    return -1;
}

boolean isValidAlias(const char *alias) {
    if (alias == NULL) {
        return false;
    }

    if (strlen(alias) >= BOOKMARK_ALIAS_MAX) {
        return false;
    }
    
    return true;
}

void initBookmarkManager(BookmarkManager *BM) {
    BM->count = 0;
}

void addBookmark(BookmarkManager *BM, WebDatabase *DB, const char *alias, const char *url) {
    if (!isValidAlias(alias)) {
        printf(RED "ERROR: Alias bookmark tidak valid!\n" RESET);
        return;
    }

    if (findBookmarkIndex(BM, alias) != -1) {
        printf(RED "ERROR: Alias '%s' sudah digunakan!\n" RESET, alias);
        return;
    }

    if (!isValidURL((char *)url)) {
        printf(RED "ERROR: URL tidak valid!\n" RESET);
        return;
    }

    if (searchDatabase(*DB, (char *)url) == -1) {
        printf(RED "ERROR: URL '%s' tidak ditemukan di database!\n" RESET, url);
        return;
    }

    if (BM->count >= BOOKMARK_MAX_AMOUNT) {
        printf(RED "ERROR: Bookmark sudah penuh!\n" RESET);
        return;
    }

    strncpy(BM->entries[BM->count].alias, alias, BOOKMARK_ALIAS_MAX - 1);
    BM->entries[BM->count].alias[BOOKMARK_ALIAS_MAX - 1] = '\0';
    strncpy(BM->entries[BM->count].url, url, MAX_URL - 1);
    BM->entries[BM->count].url[MAX_URL - 1] = '\0';
    BM->count++;

    printf(GREEN "Bookmark '%s' berhasil ditambahkan untuk %s.\n" RESET, alias, url);
}

void viewBookmark(BookmarkManager BM) {
    if (BM.count == 0) {
        printf(GRAY "Bookmark kosong.\n" RESET);
        return;
    }

    printf(GREEN "Daftar Bookmark:\n" RESET);
    printf("%-5s %-20s %s\n", "No", "Alias", "URL");
    for (int i = 0; i < BM.count; i++) {
        printf("%-5d %-20s %s\n", i + 1, BM.entries[i].alias, BM.entries[i].url);
    }
}

void deleteBookmark(BookmarkManager *BM, const char *alias) {
    if (!isValidAlias(alias)) {
        printf(RED "ERROR: Alias bookmark tidak valid!\n" RESET);
        return;
    }

    int idx = findBookmarkIndex(BM, alias);
    if (idx == -1) {
        printf(RED "ERROR: Bookmark dengan alias '%s' tidak ditemukan!\n" RESET, alias);
        return;
    }

    for (int i = idx; i < BM->count - 1; i++) {
        BM->entries[i] = BM->entries[i + 1];
    }
    BM->count--;

    printf(GREEN "Bookmark '%s' berhasil dihapus.\n" RESET, alias);
}

boolean getBookmarkUrl(BookmarkManager *BM, const char *alias, char *urlOut) {
    if (!isValidAlias(alias)) {
        printf(RED "ERROR: Alias bookmark tidak valid!\n" RESET);
        return false;
    }

    int idx = findBookmarkIndex(BM, alias);
    if (idx == -1) {
        printf(RED "ERROR: Bookmark dengan alias '%s' tidak ditemukan!\n" RESET, alias);
        return false;
    }

    strcpy(urlOut, BM->entries[idx].url);
    return true;
}