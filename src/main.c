#include <stdio.h>
#include "header/menu.h" 

int main() {
    int long value;
    WebDatabase DB;
    LCG generator;
    CacheMap C;
    WebGraph G;
    PageManager PM;
    DownloadQueue myQueue;
    tabManager tm;
    
    CreateQueueEmpty(&myQueue);
    setupDummyWebsites(&DB);
    initLCG(&generator, (int)(long)&value); 
    createCache(&C);
    initTabs(&tm);
    createWebGraph(&G, DB);
    graphRelation(&G);
    startMenu(&DB, &generator, &C, &G, &PM, &myQueue, &tm);

    return 0;
}
