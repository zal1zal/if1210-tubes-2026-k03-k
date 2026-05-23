#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../header/tabs.h"

int isValid(char *str, int *result){
    int len = strlen(str);
    if (len == 0 || len > 6) return 0;
    for(int i = 0; i < len; i++){
        if (str[i] < '0' || str[i] > '9') return 0;
    }
    *result = atoi(str);
    if (*result <= 0) return 0;
    return 1;
}

void initTabs(tabManager *tabm){
    tabm->count = 1;
    tabm->activeIdx = 0;
    tabm->tabCounter = 2;

    strcpy(tabm->tabs[0].name, "TAB1");
    strcpy(tabm->tabs[0].currentURL, "");
    initStack(&(tabm->tabs[0].backStack));
    initStack(&(tabm->tabs[0].forwardStack));
    tabm->tabs[0].isPageOpen = false;
}

void checktab (tabManager *tabm){
    printf("List of tab(s):\n");
    for(int i=0; i < tabm->count; i++){
        printf("[%d] %s\n", i+1, tabm->tabs[i].name);
    }
    printf(YELLOW "Current tab: %s\n" RESET, tabm->tabs[tabm->activeIdx].name);
}

void newtab(tabManager *tabm){
    if(tabm->count >= TABS_MAX_AMOUNT){
        printf(RED "ERROR: Jumlah tab tidak bisa melebihi batas maksimum!\n" RESET);
        return;
    }
    
    int idx = tabm->count;
    sprintf(tabm->tabs[idx].name, "TAB%d", tabm->tabCounter);

    strcpy(tabm->tabs[idx].currentURL, "");
    initStack(&(tabm->tabs[idx].backStack));
    initStack(&(tabm->tabs[idx].forwardStack));
    tabm->tabs[idx].isPageOpen = false;

    tabm->tabCounter++;
    tabm->count++;
    printf(GREEN "Tab baru (%s) berhasil dibuat!\n" RESET, tabm->tabs[idx].name);
}

void closetab(tabManager *tabm){
    if(tabm->count == 1){
        printf(RED "ERROR: Tidak bisa menutup tab, tab minimal berjumlah 1!\n" RESET);
        return;
    }

    printf(GREEN "%s berhasil ditutup.\n" RESET, tabm->tabs[tabm->activeIdx].name);
    for(int i = tabm->activeIdx; i < tabm->count - 1; i++){
        tabm->tabs[i] = tabm->tabs[i+1];
    }
    tabm->count--;
    
    if(tabm->activeIdx >= tabm->count){
        tabm->activeIdx = tabm->count - 1;
    }
}

void nexttab(tabManager *tabm, char *steps_str){
    int x = 1;
    if (strlen(steps_str) > 0) {
        if (!isValid(steps_str, &x)) {
            printf(RED "ERROR: Input tidak valid!\n" RESET);
            return;
        }
    }
    int newIdx = tabm->activeIdx + x;
    if(newIdx >= tabm->count){
        printf(RED "ERROR: Posisi tab tidak valid!\n" RESET);
        return;
    }
    tabm->activeIdx = newIdx;
    printf(GREEN "Tab saat ini berhasil diganti ke %s.\n" RESET, tabm->tabs[tabm->activeIdx].name);
}

void prevtab(tabManager *tabm, char *steps_str){
    int x = 1;
    if (strlen(steps_str) > 0) {
        if (!isValid(steps_str, &x)) {
            printf(RED "ERROR: Input tidak valid!\n" RESET);
            return;
        }
    }
    int newIdx = tabm->activeIdx - x;
    if(newIdx < 0){
        printf(RED "ERROR: Posisi tab tidak valid!\n" RESET);
        return;
    }
    tabm->activeIdx = newIdx;
    printf(GREEN "Tab saat ini berhasil diganti ke %s.\n" RESET, tabm->tabs[tabm->activeIdx].name);
}