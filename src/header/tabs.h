#ifndef TABS_H
#define TABS_H

#include "history.h" 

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

#endif