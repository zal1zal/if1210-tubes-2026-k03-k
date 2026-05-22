#ifndef MENU_H
#define MENU_H

#include <stdio.h>
#include "../header/database.h"
#include "../header/open-page.h"
#include "../header/page-management.h"
#include "../header/web-graph.h"
#include "../header/download.h"
#include "../header/exit.h"
#include "../header/tabs.h"
#include "../header/back-forward.h"
#include "../header/discovery.h"
#include "../header/search.h"
#include "../header/global-history.h"
#include "../header/bookmark.h"

void welcomeInterface();

void helpMenu();

void startMenu(WebDatabase *DB, LCG *L, CacheMap *C, WebGraph *G, PageManager *PM, DownloadQueue *myQueue, tabManager *tm, GlobalHistory *GH, BookmarkManager *BM);



#endif
