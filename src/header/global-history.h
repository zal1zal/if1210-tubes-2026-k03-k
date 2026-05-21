#ifndef GLOBAL_HISTORY_H
#define GLOBAL_HISTORY_H

#include "../header/database.h"

#define HISTORY_MAX_AMOUNT 20

typedef struct {
    char url[MAX_URL];
    int lastAccessTime;
} GlobalHistoryEntry;

typedef struct {
    GlobalHistoryEntry entries[HISTORY_MAX_AMOUNT];
    int count;
    int accessCounter;
} GlobalHistory;

void initGlobalHistory(GlobalHistory *H);
void recordGlobalHistory(GlobalHistory *H, const char *url);
void displayGlobalHistory(GlobalHistory H);

#endif
