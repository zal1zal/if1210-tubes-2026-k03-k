#include <stdio.h>
#include "header/menu.h" 

int main() {
    LCG L;
    WebDatabase DB;
    CacheMap C;
    WebGraph G;
    PageManager PM;
    DownloadQueue myQueue;
    tabManager tm;
    GlobalHistory GH;
    BookmarkManager BM;
    
    CreateQueueEmpty(&myQueue);
    initLCG(&L);
    setupDummyWebsites(&DB);
    createCache(&C);
    initTabs(&tm);
    createWebGraph(&G, DB);
    graphRelation(&G);
    initGlobalHistory(&GH);
    initBookmarkManager(&BM);
    welcomeInterface();
    startMenu(&DB, &L, &C, &G, &PM, &myQueue, &tm, &GH, &BM);

    return 0;
}
