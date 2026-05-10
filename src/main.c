#include <stdio.h>
#include "header/menu.h" 

int main() {
    int value; 
    WebDatabase DB;
    LCG generator;
    CacheMap C;
    WebGraph G;
    DownloadQueue myQueue;
    
    CreateQueueEmpty(&myQueue);
    setupDummyWebsites(&DB);
    initLCG(&generator, (int)(long)&value); 
    createCache(&C);
    createWebGraph(&G, DB);
    graphRelation(&G);
    startMenu(&DB, &generator, &C, &G, &myQueue);
    
    return 0;
}