#ifndef OPENPAGE_H
#define OPENPAGE_H

#include <stdlib.h>
#include "../header/database.h"
#include "../header/cache.h"
#include "../header/web-graph.h"
#include "../header/warna.h"


typedef struct PageNode {
    char url[MAX_URL];
    struct PageNode *next;
} PageNode;

typedef struct {
    PageNode *head;
    int size;
} PageList;

void initPageList(PageList *PL);
void appendPage(PageList *PL, const char *url);
void displayPageList(PageList *PL);
void freePageList(PageList *PL);

int searchDatabase(WebDatabase W, char *url);
boolean openPage(WebDatabase W, CacheMap *C, WebGraph *G, char *url);

#endif
