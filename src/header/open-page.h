#ifndef OPENPAGE_H
#define OPENPAGE_H

#include <stdio.h>
#include "database.h"

void openPage(WebDatabase W,  char *url);

int searchDatabase(WebDatabase W, char *url);

#endif