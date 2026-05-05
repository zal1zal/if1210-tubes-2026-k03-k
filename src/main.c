#include <stdio.h>
#include "../header/menu.h" 

int main() {
    int value; 
    WebDatabase DB;
    LCG generator;
    CacheMap C;
    WebGraph G;
    
    setupDummyWebsites(&DB);
    initLCG(&generator, (int)(long)&value); 
    createCache(&C);
    createWebGraph(&G, DB);
    graphRelation(&G);
    startMenu(&DB, &generator, &C, &G);

    return 0;
}