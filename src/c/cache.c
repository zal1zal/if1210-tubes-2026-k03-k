#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "../header/cache.h"

int hashUrl(char *url) {
    int sum = 0;
    while (*url) {
        sum += (*url);
        url++;
    }
    return sum % CACHE_MAX_AMOUNT;
}

void createCache(CacheMap *C) {
    C->size = 0;
    for (int i = 0; i < CACHE_MAX_AMOUNT; i++) C->amounts[i] = NULL;
}

char* findCache(CacheMap *C, char *url) {
    int amount = hashUrl(url);
    CacheNode *curr = C->amounts[amount];
    while (curr) {
        if (strcmp(curr->url, url) == 0) return curr->content;
        curr = curr->next;
    }
    return NULL;
}

void addCache(CacheMap *C, char *url, char *content) {
    int amount = hashUrl(url);

    CacheNode *curr = C->amounts[amount];
    while (curr) {
        if (strcmp(curr->url, url) == 0) {
            strncpy(curr->content, content, MAX_CONTENT - 1);
            curr->content[MAX_CONTENT - 1] = '\0';
            return;
        }
        curr = curr->next;
    }

    if (C->size >= CACHE_MAX_AMOUNT) {
        for (int i = 0; i < CACHE_MAX_AMOUNT; i++) {
            if (C->amounts[i]) {
                CacheNode *evict = C->amounts[i];
                C->amounts[i] = evict->next;
                free(evict);
                C->size--;
                break;
            }
        }
    }

    CacheNode *newNode = (CacheNode*)malloc(sizeof(CacheNode));
    if (!newNode) return;
    strncpy(newNode->url, url, MAX_URL - 1);
    newNode->url[MAX_URL - 1] = '\0';
    strncpy(newNode->content, content, MAX_CONTENT - 1);
    newNode->content[MAX_CONTENT - 1] = '\0';
    newNode->next = C->amounts[amount];
    C->amounts[amount] = newNode;
    C->size++;
}

void deleteCache(CacheMap *C, char *url) {
    int amount = hashUrl(url);
    CacheNode *curr = C->amounts[amount];
    CacheNode *prev = NULL;

    while (curr) {
        if (strcmp(curr->url, url) == 0) {
            if (prev) prev->next = curr->next;
            else C->amounts[amount] = curr->next;
            free(curr);
            C->size--;
            printf(GREEN "[Status: Cache-Hit] URL ditemukan di cache dan telah dibersihkan.\n" RESET);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}