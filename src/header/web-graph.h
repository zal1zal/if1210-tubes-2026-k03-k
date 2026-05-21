#ifndef WEBGRAPH_H
#define WEBGRAPH_H

#include "../header/graph-database.h"
#include "../header/open-page.h"
#include "../header/global-history.h"

void displayLinkedPages(WebGraph G, int currentId);
int getLinkedId(WebGraph G, int currentId, int sequenceNum);
void openLinkedPage(WebDatabase *DB, CacheMap *C, WebGraph *G, GlobalHistory *H, char *str);

#endif
