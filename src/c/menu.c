#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "../header/menu.h"


void startMenu(WebDatabase *DB, LCG *generator, CacheMap *C, WebGraph *G, DownloadQueue *myQueue) {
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
            int dbIdx = searchDatabase(*DB, url);
            if (dbIdx != -1) {
                G->activeNodeId = DB->data[dbIdx].id;
            }
            openPage(*DB, C, G, url);
        }
        else if (strncmp(command, "openlinked ", 11) == 0) { 
            int seq = atoi(command + 11);
            openLinkedPage(DB, C, G, seq);
        }
        else if (strncmp(command, "download ", 9) == 0) {
            char *url = command + 9;
            command_download(url, myQueue);
        }
        else if (strcmp(command, "tick") == 0) {
            command_tick(myQueue);
        }
        else if (strcmp(command, "exit") == 0) {
            exitProgram();
            break;
        }
    }
}