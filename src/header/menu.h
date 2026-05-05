#ifndef MENU_H
#define MENU_H

#include <stdio.h>
#include "database.h"
#include "discovery.h"
#include "search.h"
#include "open-page.h"

void startMenu(WebDatabase *DB, LCG *generator, CacheMap *C);

void welcomeInterface();

#endif