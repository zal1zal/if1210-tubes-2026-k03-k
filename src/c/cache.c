#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "../header/cache.h"

int hashUrl(char *key) {
    int sum = 0;
    while (*key) {
        sum += (*key);
        key++;
    }
    return sum % CACHE_MAX_AMOUNT;
}

void createCache(CacheMap *C) {
    C->size = 0;
    C->nextAccessId = 0;
    for (int i = 0; i < CACHE_MAX_AMOUNT; i++) C->amounts[i] = NULL;
}

char* findCache(CacheMap *C, char *key) {
    int amount = hashUrl(key);
    CacheNode *curr = C->amounts[amount];
    while (curr) {
        if (strcmp(curr->key, key) == 0) {
            curr->accessId = C->nextAccessId++;
            return curr->value;
        }
        curr = curr->next;
    }
    return NULL;
}

void addCache(CacheMap *C, char *key, char *value) {
    int amount = hashUrl(key);

    CacheNode *curr = C->amounts[amount];
    while (curr) {
        if (strcmp(curr->key, key) == 0) {
            strncpy(curr->value, value, MAX_CONTENT - 1);
            curr->value[MAX_CONTENT - 1] = '\0';
            curr->accessId = C->nextAccessId++;
            return;
        }
        curr = curr->next;
    }

    if (C->size >= CACHE_MAX_AMOUNT) {
        int minId = -1;
        int minIdx = -1;
        CacheNode *minPrev = NULL;
        CacheNode *minNode = NULL;

        for (int i = 0; i < CACHE_MAX_AMOUNT; i++) {
            CacheNode *curr = C->amounts[i];
            CacheNode *prev = NULL;
            while (curr) {
                if (minId == -1 || curr->accessId < minId) {
                    minId = curr->accessId;
                    minIdx = i;
                    minPrev = prev;
                    minNode = curr;
                }
                prev = curr;
                curr = curr->next;
            }
        }

        if (minNode) {
            if (minPrev) minPrev->next = minNode->next;
            else C->amounts[minIdx] = minNode->next;
            free(minNode);
            C->size--;
        }
    }

    CacheNode *newNode = (CacheNode*)malloc(sizeof(CacheNode));
    if (!newNode) return;
    newNode->accessId = C->nextAccessId++;
    strncpy(newNode->key, key, MAX_URL - 1);
    newNode->key[MAX_URL - 1] = '\0';
    strncpy(newNode->value, value, MAX_CONTENT - 1);
    newNode->value[MAX_CONTENT - 1] = '\0';
    newNode->next = C->amounts[amount];
    C->amounts[amount] = newNode;
    C->size++;
}

void deleteCache(CacheMap *C, char *key) {
    int amount = hashUrl(key);
    CacheNode *curr = C->amounts[amount];
    CacheNode *prev = NULL;

    while (curr) {
        if (strcmp(curr->key, key) == 0) {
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