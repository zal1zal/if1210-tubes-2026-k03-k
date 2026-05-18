#ifndef DATABASE_H
#define DATABASE_H

#include <stdio.h>
#include "../header/boolean.h"

#define MAX_WEB_PAGES 100
#define MAX_URL 100
#define MAX_CONTENT 1000

typedef struct {
    int id;
    char url[MAX_URL];
    char content[MAX_CONTENT];
} WebPage;

typedef struct {
    WebPage data[MAX_WEB_PAGES]; 
    int nEff;                    
} WebDatabase;

void setupDummyWebsites(WebDatabase *W);
boolean isValidURL(char *url);

#endif