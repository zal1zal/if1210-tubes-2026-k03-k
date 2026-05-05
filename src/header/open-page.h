#ifndef OPENPAGE_H
#define OPENPAGE_H

#include "database.h"
#include "cache.h"

int searchDatabase(WebDatabase W, char *url);

void openPage(WebDatabase W, CacheMap *C, char *url);

#endif
