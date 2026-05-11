#ifndef HISTORY_H
#define HISTORY_H

// Batas maksimal riwayat per tab
#define MAX_HISTORY 30

typedef struct {
    char urls[MAX_HISTORY][255];
    int top;
} HistoryStack;

// Prototipe fungsi manajemen history
void initStack(HistoryStack *S);
int isEmpty(HistoryStack S);
int isFull(HistoryStack S);
void push(HistoryStack *S, char *url);
void pop(HistoryStack *S, char *result);

#endif
