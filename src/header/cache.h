#ifndef CACHE_H
#define CACHE_H

#include <stdio.h>
#include <string.h>
#include "database.h"

#define CACHE_MAX_AMOUNT 10

typedef struct {
    char url[MAX_URL];
    char content[MAX_CONTENT];
} CacheEntry;

typedef struct {
    CacheEntry buffer[CACHE_MAX_AMOUNT];
    int Size;
} CacheMap;

void createCache(CacheMap *C);
int findCache(CacheMap *C, char *url);
void addCache(CacheMap *C, char *url, char *content);
void deleteCache(CacheMap *C, char *url);

void shiftLeft(CacheMap *C, int startIdx);
void updateRecent(CacheMap *C, int idx);

#endif