#include <stdio.h>
#include <string.h>

#include "../header/discovery.h"

void initLCG(LCG *L, int x) {
    L->a = 1103515245;
    L->c = 12345;
    L->m = 2147483647;
    L->x = x;
}

int randomLCG(LCG *L) {
    // LCG: Xn+1 = (a * Xn + c) mod m
    L->x = (L->a * L->x + L->c) % L->m;
    return L->x;
}

boolean isChosen(int DaftarTerpilih[], int n, int id) {
    for (int i = 0; i < n; i++) {
        if (DaftarTerpilih[i] == id) {
            return true;
        }
    }
    return false;
}

void discover(WebDatabase W, LCG *L) {
    int target;
    int DaftarTerpilih[5];
    int count = 0;
    
    if (W.nEff == 0) {
        printf("Database kosong\n");
        return;
    }

    if (W.nEff < 5) {
        target = W.nEff;
    } else {
        target = 5;
    }

    printf("Berikut adalah beberapa halaman yang mungkin menarik untukmu:\n");
    while (count < target) {
        int val = randomLCG(L);
        if (val < 0) {
            val = val * -1;
        }
        int i = val % W.nEff;

        if (!isChosen(DaftarTerpilih, count, i)) {
            DaftarTerpilih[count++] = i;
            printf("- %s\n", W.data[i].url);
        }
    }
}