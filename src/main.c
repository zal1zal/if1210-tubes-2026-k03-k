#include <stdio.h>
#include "../header/menu.h" 

int main() {
    int value; 
    WebDatabase DB;
    LCG generator;
    CacheMap C;

    setupDummyWebsites(&DB);
    initLCG(&generator, (int)(long)&value); 
    CreateCache(&C);
    startMenu(&DB, &generator, &C);

    return 0;
}