#ifndef HISTORY_H
#define HISTORY_H

#include "database.h"
#include "cache.h"
#include "web-graph.h"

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

void historyOpen(HistoryStack *backStack, HistoryStack *forwardStack, char *currentURL, char *newURL, WebDatabase W, CacheMap *C, WebGraph *G);
void historyBack(HistoryStack *backStack, HistoryStack *forwardStack, char *currentURL, WebDatabase W, CacheMap *C, WebGraph *G);
void historyForward(HistoryStack *backStack, HistoryStack *forwardStack, char *currentURL, WebDatabase W, CacheMap *C, WebGraph *G);

#endif
