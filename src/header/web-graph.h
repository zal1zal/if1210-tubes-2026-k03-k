#ifndef WEBGRAPH_H
#define WEBGRAPH_H

#include "../header/graph-database.h"
#include "../header/open-page.h"

void displayLinkedPages(WebGraph G, int currentId);
int getLinkedId(WebGraph G, int currentId, int sequenceNum);
void openLinkedPage(WebDatabase *DB, CacheMap *C, WebGraph *G, char *str);

#endif