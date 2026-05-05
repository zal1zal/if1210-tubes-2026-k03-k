#ifndef MENU_H
#define MENU_H

#include <stdio.h>
#include "database.h"
#include "discovery.h"
#include "search.h"

void startMenu(WebDatabase *DB, LCG *generator);

void welcomeInterface();

#endif