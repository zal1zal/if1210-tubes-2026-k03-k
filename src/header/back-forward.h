#ifndef TAB_HISTORY_H
#define TAB_HISTORY_H

#include "../header/database.h"
#include "../header/cache.h"
#include "../header/web-graph.h"
#include "../header/global-history.h"

#define MAX_HISTORY 30

typedef struct {
    char urls[MAX_HISTORY][255];
    int top;
} HistoryStack;

void initStack(HistoryStack *S);
int isEmpty(HistoryStack S);
int isFull(HistoryStack S);
void push(HistoryStack *S, char *url);
void pop(HistoryStack *S, char *result);

void historyOpen(HistoryStack *backStack, HistoryStack *forwardStack, char *currentURL, char *newURL, WebDatabase W, CacheMap *C, WebGraph *G, GlobalHistory *H);
void viewTabHistory(HistoryStack backStack, HistoryStack forwardStack, char *currentURL);
void historyBack(HistoryStack *backStack, HistoryStack *forwardStack, char *currentURL, WebDatabase W, CacheMap *C, WebGraph *G, GlobalHistory *H, char *steps_str);
void historyForward(HistoryStack *backStack, HistoryStack *forwardStack, char *currentURL, WebDatabase W, CacheMap *C, WebGraph *G, GlobalHistory *H, char *steps_str);

#endif
