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
    
    CreateQueueEmpty(&myQueue);
    initLCG(&L);
    setupDummyWebsites(&DB);
    createCache(&C);
    initTabs(&tm);
    createWebGraph(&G, DB);
    graphRelation(&G);
    welcomeInterface();
    startMenu(&DB, &L, &C, &G, &PM, &myQueue, &tm);

    return 0;
}
