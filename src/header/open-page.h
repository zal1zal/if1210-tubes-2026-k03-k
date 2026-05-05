#ifndef OPENPAGE_H
#define OPENPAGE_H

#include "../header/database.h"
#include "../header/cache.h"
#include "../header/web-graph.h"

int searchDatabase(WebDatabase W, char *url);

void openPage(WebDatabase W, CacheMap *C, WebGraph *G, char *url);

#endif