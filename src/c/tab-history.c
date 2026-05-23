#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../header/tab-history.h"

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

void viewTabHistory(HistoryStack backStack, HistoryStack forwardStack, char *currentURL) {
    int idx = 0;
    for (int i = 0; i <= backStack.top; i++) {
        printf("[%d] %s\n", idx++, backStack.urls[i]);
    }
    
    if (strlen(currentURL) > 0) {
        printf("[%d] %s <- YOU ARE HERE\n", idx++, currentURL);
    } else {
        printf("[%d] Kosong <- YOU ARE HERE\n", idx++);
    }
    
    for (int i = forwardStack.top; i >= 0; i--) {
        printf("[%d] %s\n", idx++, forwardStack.urls[i]);
    }
}
