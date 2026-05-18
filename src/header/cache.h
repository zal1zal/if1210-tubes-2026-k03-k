#ifndef CACHE_H
#define CACHE_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../header/database.h"
#include "../header/warna.h"

#define CACHE_MAX_AMOUNT 10
#define CACHE_BUCKETS 13  /* Bilangan prima untuk distribusi bucket merata */

/* Node dalam satu bucket — chaining untuk collision handling */
typedef struct CacheNode {
    char url[MAX_URL];
    char content[MAX_CONTENT];
    struct CacheNode *next;
} CacheNode;

/* ADT Map: Hash Map dengan Separate Chaining
 * Key   = URL (string)
 * Value = Content (string)
 * Hash  = sum ASCII % CACHE_BUCKETS                */
typedef struct {
    CacheNode *buckets[CACHE_BUCKETS];
    int size;
} CacheMap;

int   hashUrl(const char *url);
void  createCache(CacheMap *C);
char* findCache(CacheMap *C, char *url);   /* Return: pointer content, atau NULL jika tidak ada */
void  addCache(CacheMap *C, char *url, char *content);
void  deleteCache(CacheMap *C, char *url);

#endif