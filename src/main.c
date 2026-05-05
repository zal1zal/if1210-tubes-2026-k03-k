#include <stdio.h>
#include "../header/menu.h" 

int main() {
    int value; 
    WebDatabase DB;
    LCG generator;

    setupDummyWebsites(&DB);
    initLCG(&generator, (int)(long)&value); 
    startMenu(&DB, &generator);

    return 0;
}