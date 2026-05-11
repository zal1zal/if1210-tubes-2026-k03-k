#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../header/menu.h"

void startMenu(WebDatabase *DB, LCG *generator, CacheMap *C, WebGraph *G, PageManager *PM, DownloadQueue *myQueue, tabManager *tm) {
    char command[150];
    
    printf("Selamat datang Gnome!\n");

    while (true) {
        printf(">>> ");
        if (fgets(command, sizeof(command), stdin) == NULL) break;
        command[strcspn(command, "\n")] = 0;

        Tab *currTab = &tm->tabs[tm->activeIdx];

        if (strcmp(command, "discover") == 0) {
            discover(*DB, generator);
        } 
        else if (strncmp(command, "search ", 7) == 0) {
            char *query = command + 7;
            searching(*DB, query);
        }
        else if (strncmp(command, "open ", 5) == 0) {
            char *url = command + 5;
            historyOpen(&(currTab->backStack), &(currTab->forwardStack), currTab->currentURL, url, *DB, C, G);
        }
        else if (strcmp(command, "back") == 0) {
            historyBack(&(currTab->backStack), &(currTab->forwardStack), currTab->currentURL, *DB, C, G);
        }
        else if (strcmp(command, "forward") == 0) {
            historyForward(&(currTab->backStack), &(currTab->forwardStack), currTab->currentURL, *DB, C, G);
        }
        else if (strcmp(command, "checktab") == 0) {
            checktab(tm);
        } 
        else if (strcmp(command, "newtab") == 0) {
            newtab(tm);
        } 
        else if (strcmp(command, "closetab") == 0) {
            closetab(tm);
        } 
        else if (strcmp(command, "nexttab") == 0) {
            nexttab(tm);
        } 
        else if (strcmp(command, "prevtab") == 0) {
            prevtab(tm);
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
        else if (strncmp(command, "add_page ", 9) == 0) {
            char *url = command + 9;
            addPage(DB, G, PM, url); 
        }
        else if (strncmp(command, "edit_page ", 10) == 0) {
            char *url = command + 10;
            editPage(DB, G, C, PM, url);
        }
        else if (strncmp(command, "delete_page ", 12) == 0) {
            char *url = command + 12;
            deletePage(DB, G, C, url);
        }
        else if (strcmp(command, "exit") == 0) {
            exitProgram();
            break;
        }
    }
}