#ifndef SEARCH_H
#define SEARCH_H

#include <stdio.h>

#include "../header/boolean.h"
#include "../header/database.h"
#include "../header/warna.h"

char toLowerChar(char c);

boolean isSubstring(char *source, char *query);

void bubbleSortURL(WebDatabase *W);

int  binarySearchURL(WebDatabase *W, char *query);

void search(WebDatabase W, char *query);

#endif