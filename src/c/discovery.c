#include <stdio.h>
#include <string.h>

#include "../header/discovery.h"

void CreateSetEmpty(DiscoverSet *S) {
    S->count = 0;
}

boolean IsSetFull(DiscoverSet S) {
    return S.count >= MAX_WEB_PAGES;
}

boolean IsMember(DiscoverSet S, int el) {
    for (int i = 0; i < S.count; i++) {
        if (S.elements[i] == el) return true;
    }
    return false;
}

void AddSet(DiscoverSet *S, int el) {
    if (!IsMember(*S, el) && !IsSetFull(*S)) {
        S->elements[S->count] = el;
        S->count++;
    }
}

void initLCG(LCG *L) {
    L->a = 21;
    L->c = 31;
    L->m = 100;
    L->x = 35;
}

int randomLCG(LCG *L) {
    L->x = (L->a * L->x + L->c) % L->m;
    return L->x;
}

void discover(WebDatabase W, LCG *L) {
    if (W.nEff == 0) {
        printf(RED "Database kosong\n" RESET);
        return;
    }

    int target = (W.nEff < 5) ? W.nEff : 5;

    DiscoverSet terpilih;
    CreateSetEmpty(&terpilih);

    printf(MAGENTA "Berikut adalah beberapa halaman yang mungkin menarik untukmu:\n" RESET);
    while (terpilih.count < target) {
        int val = randomLCG(L);
        if (val < 0) val = -val;
        int i = val % W.nEff;

        if (!IsMember(terpilih, i)) {
            AddSet(&terpilih, i);
            printf(CYAN "- %s\n" RESET, W.data[i].url);
        }
    }
}