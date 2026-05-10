#ifndef TABS_H
#define TABS_H

#define TABS_MAX_AMOUNT 100

typedef struct{
    char name[10];
}Tab;

typedef struct{
    Tab tabs[TABS_MAX_AMOUNT];
    int count;
    int tabCounter;
    int activeIdx;
} tabManager;

void initTabs(tabManager *tabm);

void checktab(tabManager *tabm);

void newtab(tabManager *tabm);

void closetab(tabManager *tabm);

void prevtab(tabManager *tabm);

void nexttab(tabManager *tabm);

int isValid(char *str, int *result);

#endif
