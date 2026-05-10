#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../header/tabs.h"

int isValid(char *str, int *result){
    int len = strlen(str);

    if (len == 0 || len > 6){
        return 0;
    }

    for(int i = 0; i < len; i++){
        if (str[i] < '0' || str[i] > '9'){
            return 0;
        }
    }
    *result = atoi(str);
    if (*result <= 0){
        return 0;
    }
    return 1;
    
}


void initTabs(tabManager *tabm){
    tabm -> count = 0;
    tabm -> activeIdx = 0;
    tabm -> tabCounter = 1;

    strcpy(tabm -> tabs[0].name, "TAB1");
    tabm -> count = 1;
    tabm -> tabCounter = 2;
}

void checktab (tabManager *tabm){
    printf("List of tab(s):\n");
    for(int i=0; i < tabm -> count; i++){
        printf("[%d] %s\n", i+1, tabm -> tabs[i].name);
    }
    printf("Current tab: %s\n", tabm -> tabs[tabm -> activeIdx].name);
}

void newtab(tabManager *tabm){
    if(tabm -> count >= TABS_MAX_AMOUNT){
        printf("ERROR: Jumlah tab tidak bisa melebihi batas maksimum!\n");
        return;
    }
    char tabBaru[10];
    sprintf(tabBaru, "TAB%d", tabm -> tabCounter);
    strcpy(tabm -> tabs[tabm -> count].name, tabBaru);

    tabm -> tabCounter++;
    tabm -> count++;
    printf("Tab baru (%s) berhasil dibuat!\n", tabBaru);
}

void closetab(tabManager *tabm){
    if(tabm -> count == 1){
        printf("ERROR: Tidak bisa menutup tab, tab minimal berjumlah 1!\n");
        return;
    }

    printf("%s berhasil ditutup\n", tabm -> tabs[tabm -> activeIdx].name);
    for(int i = tabm -> activeIdx; i  < tabm -> count -1; i++){
        tabm -> tabs[i] = tabm -> tabs[i+1];
    }
    tabm -> count--;
    
    if(tabm -> activeIdx >= tabm -> count){
        tabm -> activeIdx = tabm -> count -1;
    }
}

void nexttab(tabManager *tabm){
    char teks[20];
    scanf("%s", teks);
    int x;
    if (!isValid(teks, &x)) {
        printf("ERROR: Input tidak valid!\n");
        return;
    }
    int newIdx = tabm -> activeIdx + x;
    if(newIdx >= tabm -> count){
        printf("ERROR: Posisi tab tidak valid!\n");
        return;
    }
    tabm -> activeIdx = newIdx;
    printf("Tab saat ini berhasil diganti ke %s.\n", tabm -> tabs[tabm -> activeIdx].name);
}

void prevtab(tabManager *tabm){
    char teks[20];
    scanf("%s", teks);
    int x;
    if (!isValid(teks, &x)) {
        printf("ERROR: Input tidak valid!\n");
        return;
    }
    int newIdx = tabm -> activeIdx - x;
    if(newIdx < 0){
        printf("ERROR: Posisi tab tidak valid!\n");
        return;
    }
    tabm -> activeIdx = newIdx;
    printf("Tab saat ini berhasil diganti ke %s.\n", tabm -> tabs[tabm -> activeIdx].name);
}