// Include any necessary headers
#include <stdio.h>
#include "../header/discovery.h"
#include "../header/search.h"
#include "../header/menu.h" // Header baru untuk membungkus logika menu

int main() {
    int value; 
    WebDatabase DB;
    LCG generator;

    setupDummyWebsites(&DB);
    initLCG(&generator, (int)(long)&value); 
    startMenu(&DB, &generator);

    return 0;
}