#include <stdio.h>
#include <string.h>
#include <stdlib.h>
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

void historyOpen(HistoryStack *backStack, HistoryStack *forwardStack, char *currentURL, char *newURL, WebDatabase W, CacheMap *C, WebGraph *G, GlobalHistory *H) {
    if (!isValidURL(newURL)) {
        printf(RED "URL tidak valid!\n" RESET);
        return;
    }
    if (!openPage(W, C, G, newURL)) {
        return;
    }
    if (strlen(currentURL) > 0) {
        push(backStack, currentURL);
    }
    initStack(forwardStack);
    strcpy(currentURL, newURL);
    recordGlobalHistory(H, newURL);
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

void historyBack(HistoryStack *backStack, HistoryStack *forwardStack, char *currentURL, WebDatabase W, CacheMap *C, WebGraph *G, GlobalHistory *H, char *steps_str) {
    int steps = 1;
    if (strlen(steps_str) > 0) {
        boolean valid = true;
        int len = strlen(steps_str);
        if (len == 0 || len > 6) valid = false;
        for (int i = 0; i < len; i++) {
            if (steps_str[i] < '0' || steps_str[i] > '9') {
                valid = false;
                break;
            }
        }
        if (valid) {
            long long val = atoll(steps_str);
            if (val <= 0 || val > 999999) valid = false;
            else steps = (int)val;
        }
        if (!valid) {
            printf(RED "ERROR: Masukan tidak valid\n" RESET);
            return;
        }
    }

    if (strlen(currentURL) == 0) {
        printf(RED "ERROR: BACK TIDAK BISA DIJALANKAN KARENA TIDAK ADA HALAMAN SEBELUMNYA!\n" RESET);
        return;
    } else if (isEmpty(*backStack)) {
        printf(RED "ERROR: BACK TIDAK BISA DIGUNAKAN LAGI KARENA TIDAK ADA HALAMAN SEBELUMNYA!\n" RESET);
        openPage(W, C, G, currentURL);
        return;
    }

    int validSteps = steps;
    if (validSteps > backStack->top + 1) {
        validSteps = backStack->top + 1;
    }

    for (int i = 0; i < validSteps; i++) {
        push(forwardStack, currentURL);
        pop(backStack, currentURL);
    }
    if (steps > 1) {
        printf("BACK: KEMBALI KE HALAMAN %s # INDEX %d -> 0\n", currentURL, validSteps);
    } else {
        printf("BACK: KEMBALI KE HALAMAN %s\n", currentURL);
    }
    if (openPage(W, C, G, currentURL)) {
        recordGlobalHistory(H, currentURL);
    }
}

void historyForward(HistoryStack *backStack, HistoryStack *forwardStack, char *currentURL, WebDatabase W, CacheMap *C, WebGraph *G, GlobalHistory *H, char *steps_str) {
    int steps = 1;
    if (strlen(steps_str) > 0) {
        boolean valid = true;
        int len = strlen(steps_str);
        if (len == 0 || len > 6) valid = false;
        for (int i = 0; i < len; i++) {
            if (steps_str[i] < '0' || steps_str[i] > '9') {
                valid = false;
                break;
            }
        }
        if (valid) {
            long long val = atoll(steps_str);
            if (val <= 0 || val > 999999) valid = false;
            else steps = (int)val;
        }
        if (!valid) {
            printf(RED "ERROR: Masukan tidak valid\n" RESET);
            return;
        }
    }

    if (strlen(currentURL) == 0) {
        printf(RED "ERROR: FORWARD TIDAK BISA DIJALANKAN KARENA TIDAK ADA HALAMAN SELANJUTNYA!\n" RESET);
        return;
    } else if (isEmpty(*forwardStack)) {
        printf(RED "ERROR: FORWARD TIDAK BISA DIJALANKAN KARENA TIDAK ADA HALAMAN SELANJUTNYA!\n" RESET);
        openPage(W, C, G, currentURL);
        return;
    }

    int validSteps = steps;
    if (validSteps > forwardStack->top + 1) {
        validSteps = forwardStack->top + 1;
    }

    for (int i = 0; i < validSteps; i++) {
        push(backStack, currentURL);
        pop(forwardStack, currentURL);
    }
    if (steps > 1) {
        printf("FORWARD: KEMBALI KE HALAMAN %s # INDEX %d -> 0\n", currentURL, validSteps);
    } else {
        printf("FORWARD: KEMBALI KE HALAMAN %s\n", currentURL);
    }
    if (openPage(W, C, G, currentURL)) {
        recordGlobalHistory(H, currentURL);
    }
}
