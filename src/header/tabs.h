#ifndef TABS_H
#define TABS_H
#include "types.h"

void initTabs(tabManager *tabm);

void checktab(tabManager *tabm);

void newtab(tabManager *tabm);

void closetab(tabManager *tabm);

void prevtab(tabManager *tabm, int x);

void nexttab(tabManager *tabm, int x);

int isValid(char *str, int *result);

#endif
