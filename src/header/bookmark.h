#ifndef BOOKMARK_H
#define BOOKMARK_H

#include "../header/database.h"
#include "../header/boolean.h"

#define BOOKMARK_MAX_AMOUNT 20
#define BOOKMARK_ALIAS_MAX 50

typedef struct {
    char alias[BOOKMARK_ALIAS_MAX];
    char url[MAX_URL];
} BookmarkEntry;

typedef struct {
    BookmarkEntry entries[BOOKMARK_MAX_AMOUNT];
    int count;
} BookmarkManager;

int findBookmarkIndex(BookmarkManager *BM, const char *alias);
boolean isValidAlias(const char *alias);
void initBookmarkManager(BookmarkManager *BM);
void addBookmark(BookmarkManager *BM, WebDatabase *DB, const char *alias, const char *url);
void viewBookmark(BookmarkManager BM);
void deleteBookmark(BookmarkManager *BM, const char *alias);
boolean getBookmarkUrl(BookmarkManager *BM, const char *alias, char *urlOut);

#endif
