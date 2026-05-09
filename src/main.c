// Include any necessary headers
#include <stdio.h>
#include <string.h>
#include "../header/tabs.h"

int main() {
    tabManager tm;
    initTabs(&tm);
    char command[50];
    char teks[20];

    while (1) {
        printf(">>> ");
        scanf("%s", command);

        if (strcmp(command, "checktab") == 0) {
            checktab(&tm);
        } else if (strcmp(command, "newtab") == 0) {
            newtab(&tm);
        } else if (strcmp(command, "closetab") == 0) {
            closetab(&tm);
        } else if (strcmp(command, "nexttab") == 0) {
            scanf("%s", teks);
            int n;
            if (!isValid(teks, &n)) {
                printf("ERROR: Input tidak valid!\n");
            } else {
                nexttab(&tm, n);
            }
        } else if (strcmp(command, "prevtab") == 0) {
            scanf("%s", teks);
            int n;
            if (!isValid(teks, &n)) {
                printf("ERROR: Input tidak valid!\n");
            } else {
                prevtab(&tm, n);
            }
        } else if (strcmp(command, "exit") == 0) {
            break;
        }
    }
    return 0;
}
