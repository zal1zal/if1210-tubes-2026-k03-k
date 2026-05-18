#ifndef DISCOVERY_H
#define DISCOVERY_H

#include <stdio.h>
#include "../header/boolean.h"
#include "../header/database.h"
#include "../header/warna.h"

typedef struct {
    int a;
    int c;
    int m;
    int x;
} LCG;


void initLCG(LCG *L);

int randomLCG(LCG *L);

boolean isChosen(int DaftarTerpilih[], int n, int id);

void discover(WebDatabase W, LCG *L);  

#endif