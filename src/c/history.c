#include <stdio.h>
#include <string.h>
#include "../header/history.h"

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