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

/*
I.S. : BM dan alias terdefinisi
F.S. : Mengembalikan indeks dari bookmark dengan alias tersebut jika ada, -1 jika tidak ditemukan
*/
int findBookmarkIndex(BookmarkManager *BM, const char *alias);

/*
I.S. : alias terdefinisi
F.S. : Mengembalikan true jika format alias valid, false sebaliknya
*/
boolean isValidAlias(const char *alias);

/*
I.S. : BM sembarang
F.S. : BM terinisialisasi sebagai BookmarkManager kosong dengan count = 0
*/
void initBookmarkManager(BookmarkManager *BM);

/*
I.S. : BM, DB, alias, dan url terdefinisi
F.S. : Bookmark baru ditambahkan ke dalam BM jika alias belum ada, url terdaftar, dan BM belum penuh
*/
void addBookmark(BookmarkManager *BM, WebDatabase *DB, const char *alias, const char *url);

/*
I.S. : BM terdefinisi
F.S. : Menampilkan daftar seluruh bookmark di BM ke layar
*/
void viewBookmark(BookmarkManager BM);

/*
I.S. : BM dan alias terdefinisi
F.S. : Menghapus bookmark dengan alias tersebut dari BM jika ditemukan
*/
void deleteBookmark(BookmarkManager *BM, const char *alias);

/*
I.S. : BM dan alias terdefinisi, urlOut siap menampung string
F.S. : Mengembalikan true dan menyimpan url ke urlOut jika alias ditemukan di BM, false sebaliknya
*/
boolean getBookmarkUrl(BookmarkManager *BM, const char *alias, char *urlOut);

#endif
