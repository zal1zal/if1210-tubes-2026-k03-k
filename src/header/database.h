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

/*
I.S. : W sembarang
F.S. : W terisi oleh data dummy website bawaan program
*/
void setupDummyWebsites(WebDatabase *W);

/*
I.S. : url terdefinisi
F.S. : Mengembalikan true jika format url valid, false sebaliknya
*/
boolean isValidURL(char *url);

#endif