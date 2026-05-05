#include <stdio.h>
#include <string.h>
#include "../header/menu.h"


void startMenu(WebDatabase *DB, LCG *generator, CacheMap *C) {
    char command[150];

    printf("Selamat datang Gnome!\n");

    while (true) {
        printf(">>> ");
        if (fgets(command, sizeof(command), stdin) == NULL) break;
        command[strcspn(command, "\n")] = 0;

        if (strcmp(command, "discover") == 0) {
            discover(*DB, generator);
        } 
        else if (strncmp(command, "search ", 7) == 0) {
            char *query = command + 7;
            searching(*DB, query);
        }
        else if (strncmp(command, "open ", 5) == 0) {
            char *url = command + 5;
            openPage(*DB, C, url);
        }
        else if (strcmp(command, "exit") == 0) {
            break;
        }
    }
}