#ifndef GLOBAL_HISTORY_H
#define GLOBAL_HISTORY_H

#include "../header/database.h"

#define HISTORY_MAX_AMOUNT 20
#define HISTORY_TIME_MAX 20

typedef struct {
    char url[MAX_URL];
    int lastAccessOrder;
    char lastAccessTime[HISTORY_TIME_MAX];
} GlobalHistoryEntry;

typedef struct {
    GlobalHistoryEntry entries[HISTORY_MAX_AMOUNT];
    int count;
    int accessCounter;
} GlobalHistory;

int findHistoryIndex(GlobalHistory *H, const char *url);
void moveHistoryEntryToFront(GlobalHistory *H, int idx);
void setCurrentTimestamp(char *dest, int size);
void initGlobalHistory(GlobalHistory *H);
void recordGlobalHistory(GlobalHistory *H, const char *url);
void displayGlobalHistory(GlobalHistory H);

#endif