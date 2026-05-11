#include <stdio.h>
#include <string.h>
#include "../header/back-forward.h"
#include "../header/open-page.h"

void initStack(HistoryStack *S) {
    S->top = -1;
}

int isEmpty(HistoryStack S) {
    return S.top == -1;
}

int isFull(HistoryStack S) {
    return S.top == MAX_HISTORY - 1;
}

void push(HistoryStack *S, char *url) {
    if (!isFull(*S)) {
        S->top++;
        strncpy(S->urls[S->top], url, 254);
        S->urls[S->top][254] = '\0';
    }
}

void pop(HistoryStack *S, char *result) {
    if (!isEmpty(*S)) {
        strcpy(result, S->urls[S->top]);
        S->top--;
    }
}

void historyOpen(HistoryStack *backStack, HistoryStack *forwardStack, char *currentURL, char *newURL, WebDatabase W, CacheMap *C, WebGraph *G) {
    if (strlen(currentURL) > 0) {
        push(backStack, currentURL);
    }
    initStack(forwardStack);
    strcpy(currentURL, newURL);
    openPage(W, C, G, newURL);
}

void historyBack(HistoryStack *backStack, HistoryStack *forwardStack, char *currentURL, WebDatabase W, CacheMap *C, WebGraph *G) {
    if (isEmpty(*backStack)) {
        printf("[E-NFB-701]\n");
    } else {
        push(forwardStack, currentURL);
        pop(backStack, currentURL);
        openPage(W, C, G, currentURL);
    }
}

void historyForward(HistoryStack *backStack, HistoryStack *forwardStack, char *currentURL, WebDatabase W, CacheMap *C, WebGraph *G) {
    if (isEmpty(*forwardStack)) {
        printf("[E-NFB-702]\n");
    } else {
        push(backStack, currentURL);
        pop(forwardStack, currentURL);
        openPage(W, C, G, currentURL);
    }
}