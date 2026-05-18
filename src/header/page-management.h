#ifndef PAGEMANAGEMENT_H
#define PAGEMANAGEMENT_H

#include "../header/boolean.h"
#include "../header/database.h"
#include "../header/web-graph.h"
#include "../header/warna.h"

typedef struct {
    char tempWord[MAX_CONTENT];
    char targetUrl[MAX_URL];
    WebPage tempPage;
} PageManager;

int findPageIdx(WebDatabase *DB, const char *url);
int getMaxId(WebDatabase *DB);
void clearGraphEdges(WebGraph *G, int targetId);

void addPage(WebDatabase *DB, WebGraph *G, PageManager *PM, char *url);
void editPage(WebDatabase *DB, WebGraph *G, CacheMap *C, PageManager *PM, char *url);
void deletePage(WebDatabase *DB, WebGraph *G, CacheMap *C, char *url);

#endif