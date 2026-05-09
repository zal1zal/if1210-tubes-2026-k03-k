#ifndef TYPES_H
#define TYPES_H

#define TABS_MAX_AMOUNT 10

typedef struct{
    char name[10];
}Tab;

typedef struct{
    Tab tabs[TABS_MAX_AMOUNT];
    int count;
    int tabCounter;
    int activeIdx;
} tabManager;

#endif
