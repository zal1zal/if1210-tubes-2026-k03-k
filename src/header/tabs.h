#ifndef TABS_H
#define TABS_H

#include "../header/back-forward.h" 

#define TABS_MAX_AMOUNT 10

typedef struct {
    char name[10];
    unsigned int session_token; 
    char currentURL[255];
    HistoryStack backStack;    
    HistoryStack forwardStack; 
} Tab;

typedef struct {
    Tab tabs[TABS_MAX_AMOUNT];
    int activeIdx;
    int count;
    int tabCounter;
} tabManager;

void initTabManager(tabManager *TM);
void initTabs(tabManager *tabm);
void checktab(tabManager *tabm);
void newtab(tabManager *tabm);
void closetab(tabManager *tabm);
void nexttab(tabManager *tabm);
void prevtab(tabManager *tabm);

#endif