#include <stdio.h>
#include <string.h>

#include "../header/discovery.h"

void initLCG(LCG *L) {
    L->a = 5;
    L->c = 3;
    L->m = 14;
    L->x = 5;
}

int randomLCG(LCG *L) {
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
        printf(RED "Database kosong\n" RESET);
        return;
    }

    if (W.nEff < 5) {
        target = W.nEff;
    } else {
        target = 5;
    }

    printf(MAGENTA "Berikut adalah beberapa halaman yang mungkin menarik untukmu:\n" RESET);
    while (count < target) {
        int val = randomLCG(L);
        if (val < 0) {
            val = val * -1;
        }
        int i = val % W.nEff;

        if (!isChosen(DaftarTerpilih, count, i)) {
            DaftarTerpilih[count++] = i;
            printf(CYAN "- %s\n" RESET, W.data[i].url);
        }
    }
}