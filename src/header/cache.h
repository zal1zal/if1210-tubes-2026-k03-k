#ifndef CACHE_H
#define CACHE_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../header/database.h"
#include "../header/warna.h"

#define CACHE_MAX_AMOUNT 10
#define CACHE_BUCKETS 13

typedef struct CacheNode {
    char url[MAX_URL];
    char content[MAX_CONTENT];
    struct CacheNode *next;
} CacheNode;

typedef struct {
    CacheNode *buckets[CACHE_BUCKETS];
    int size;
} CacheMap;

int hashUrl(const char *url);
void createCache(CacheMap *C);
char* findCache(CacheMap *C, char *url);
void addCache(CacheMap *C, char *url, char *content);
void deleteCache(CacheMap *C, char *url);

#endif