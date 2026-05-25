#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../header/menu.h"

void welcomeInterface() {
    printf("\n");
    printf(GREEN "                                          __ _ _ __   ___  _ __ ___   ___ \n");
    printf(GREEN "                                         / _` | '_ \\ / _ \\| '_ ` _ \\ / _ \\\n");
    printf(GREEN "                                        | (_| | | | | (_) | | | | | |  __/\n");
    printf(GREEN "                                         \\__, |_| |_|\\___/|_| |_| |_|\\___|\n");
    printf(GREEN "                                          __/ |                           \n");
    printf(GREEN "                                         |___/                            \n");
    printf(CYAN  "                                       _                                     \n");
    printf(CYAN  "                                      | |                                    \n");
    printf(CYAN  "                                      | |__  _ __ _____      _____  ___ _ __ \n");
    printf(CYAN  "                                      | '_ \\| '__/ _ \\ \\ /\\ / / __|/ _ \\ '__|  \n");
    printf(CYAN  "                                      | |_) | | | (_) \\ V  V /\\__ \\  __/ |   \n");
    printf(CYAN  "                                      |_.__/|_|  \\___/ \\_/\\_/ |___/\\___|_|   \n\n" RESET);
    homePage();
}

void helpMenu() {
    printf("\n");
    printf(CYAN "=================================== " RESET "HELP MENU" CYAN " ===================================\n" RESET);
    printf(YELLOW "Halo, kamu memanggil command help. Kamu pasti sedang kebingungan. \nBerikut adalah fitur yang bisa kamu gunakan di GNOME BROWSER:\n" RESET);
    printf(GREEN "1.  discover" RESET "                   : Menampilkan daftar URL rekomendasi.\n");
    printf(GREEN "2.  search <query>" RESET "             : Mencari halaman web berdasarkan query.\n");
    printf(GREEN "3.  open <url>" RESET "                 : Membuka halaman web dengan URL tertentu.\n");
    printf(GREEN "4.  view_tab_history" RESET "           : Menampilkan riwayat halaman pada tab saat ini.\n");
    printf(GREEN "5.  back" RESET "                       : Kembali ke halaman sebelumnya.\n");
    printf(GREEN "6.  back <steps>" RESET "               : Kembali ke halaman sebelumnya sebanyak 'steps'.\n");
    printf(GREEN "7.  forward" RESET "                    : Maju ke halaman berikutnya.\n");
    printf(GREEN "8.  forward <steps>" RESET "            : Maju ke halaman berikutnya sebanyak 'steps'.\n");
    printf(GREEN "9.  checktab" RESET "                   : Mengecek status dan daftar semua tab.\n");
    printf(GREEN "10. newtab" RESET "                     : Membuka tab baru.\n");
    printf(GREEN "11. closetab" RESET "                   : Menutup tab saat ini.\n");
    printf(GREEN "12. nexttab" RESET "                    : Berpindah ke tab berikutnya.\n");
    printf(GREEN "13. prevtab" RESET "                    : Berpindah ke tab sebelumnya.\n");
    printf(GREEN "14. openlinked <node>" RESET "          : Membuka link dari halaman web saat ini.\n");
    printf(GREEN "15. download <url>" RESET "             : Mengunduh file/halaman berdasarkan URL.\n");
    printf(GREEN "16. tick" RESET "                       : Memajukan proses unduhan 1 detik/langkah.\n");
    printf(GREEN "17. add_page <url>" RESET "             : Menambahkan halaman web baru ke sistem.\n");
    printf(GREEN "18. edit_page <url>" RESET "            : Mengedit halaman web di sistem.\n");
    printf(GREEN "19. delete_page <url>" RESET "          : Menghapus halaman web dari sistem.\n");
    printf(GREEN "20. history" RESET "                    : Menampilkan global history seluruh tab.\n");
    printf(GREEN "21. add_bookmark <alias> <url>" RESET " : Menambahkan bookmark.\n");
    printf(GREEN "22. view_bookmark" RESET "              : Menampilkan seluruh bookmark.\n");
    printf(GREEN "23. delete_bookmark <alias>" RESET "    : Menghapus bookmark.\n");
    printf(GREEN "24. open_bookmark <alias>" RESET "      : Membuka halaman dari bookmark.\n");
    printf(GREEN "25. help" RESET "                       : Menampilkan panduan fitur GNOME BROWSER.\n");
    printf(GREEN "26. exit" RESET "                       : Keluar dari program.\n");
    printf(CYAN "=================================================================================\n\n" RESET);
    printf(BLUE "Silahkan masukkan command yang kamu inginkan\n" RESET);
}

void startMenu(WebDatabase *DB, LCG *L, CacheMap *C, WebGraph *G, PageManager *PM, DownloadQueue *myQueue, tabManager *tm, GlobalHistory *GH, BookmarkManager *BM) {    
    char command[150];

    while (true) {
        printf(LGREEN ">>> " RESET);
        if (fgets(command, sizeof(command), stdin) == NULL) break;
        command[strcspn(command, "\n")] = 0;

        Tab *currTab = &tm->tabs[tm->activeIdx];

        if (currTab->isPageOpen) {
            if (strcmp(command, "home") == 0) {
                homePage();
                currTab->isPageOpen = false;
            } else if (strcmp(command, "back") == 0) {
                historyBack(&(currTab->backStack), &(currTab->forwardStack), currTab->currentURL, *DB, C, G, GH, "");
            } else if (strncmp(command, "back ", 5) == 0) {
                historyBack(&(currTab->backStack), &(currTab->forwardStack), currTab->currentURL, *DB, C, G, GH, command + 5);
            } else if (strcmp(command, "forward") == 0) {
                historyForward(&(currTab->backStack), &(currTab->forwardStack), currTab->currentURL, *DB, C, G, GH, "");
            } else if (strncmp(command, "forward ", 8) == 0) {
                historyForward(&(currTab->backStack), &(currTab->forwardStack), currTab->currentURL, *DB, C, G, GH, command + 8);
            } else if (strncmp(command, "openlinked ", 11) == 0) {
                openLinkedPage(DB, C, G, GH, &(currTab->backStack), &(currTab->forwardStack), currTab->currentURL, command + 11);
            } else {
                printf(RED "Command tidak dapat digunakan saat membuka halaman! Gunakan 'home', 'back', 'forward', atau 'openlinked <x>'.\n\n" RESET);
            }
            continue;
        }

        if (strcmp(command, "discover") == 0) {
            discover(*DB, L);
        } else if (strncmp(command, "search ", 7) == 0) {
            search(*DB, command + 7);
        } else if (strncmp(command, "open ", 5) == 0) {
            currTab->isPageOpen = true;
            historyOpen(&(currTab->backStack), &(currTab->forwardStack), currTab->currentURL, command + 5, *DB, C, G, GH);

        } else if (strcmp(command, "view_tab_history") == 0) {
            viewTabHistory(currTab->backStack, currTab->forwardStack, currTab->currentURL);

        } else if (strcmp(command, "checktab") == 0) {
            checktab(tm);
        } else if (strcmp(command, "newtab") == 0) {
            newtab(tm);
        } else if (strcmp(command, "closetab") == 0) {
            closetab(tm);
        } else if (strcmp(command, "nexttab") == 0) {
            nexttab(tm, "");
        } else if (strncmp(command, "nexttab ", 8) == 0) {
            nexttab(tm, command + 8);
        } else if (strcmp(command, "prevtab") == 0) {
            prevtab(tm, "");
        } else if (strncmp(command, "prevtab ", 8) == 0) {
            prevtab(tm, command + 8);

        } else if (strncmp(command, "download ", 9) == 0) {
            command_download(command + 9, myQueue, *DB);
        } else if (strcmp(command, "tick") == 0) {
            command_tick(myQueue);

        } else if (strncmp(command, "add_page ", 9) == 0) {
            addPage(DB, G, PM, command + 9);
        } else if (strncmp(command, "edit_page ", 10) == 0) {
            editPage(DB, G, C, PM, command + 10);
        } else if (strncmp(command, "delete_page ", 12) == 0) {
            deletePage(DB, G, C, command + 12);

        } else if (strcmp(command, "history") == 0) {
            displayGlobalHistory(*GH);
        } else if (strncmp(command, "add_bookmark ", 13) == 0) {
            char alias[BOOKMARK_ALIAS_MAX];
            char url[MAX_URL];
            if (sscanf(command + 13, "%49s %255s", alias, url) == 2) {
                addBookmark(BM, DB, alias, url);
            } else {
                printf(RED "ERROR: Format command add_bookmark salah! (add_bookmark <alias> <url>)\n" RESET);
            }
        } else if (strcmp(command, "view_bookmark") == 0) {
            viewBookmark(*BM);
        } else if (strncmp(command, "delete_bookmark ", 16) == 0) {
            deleteBookmark(BM, command + 16);
        } else if (strncmp(command, "open_bookmark ", 14) == 0) {
            char urlOut[MAX_URL];
            if (getBookmarkUrl(BM, command + 14, urlOut)) {
                currTab->isPageOpen = true;
                historyOpen(&(currTab->backStack), &(currTab->forwardStack), currTab->currentURL, urlOut, *DB, C, G, GH);
            }

        } else if (strcmp(command, "help") == 0) {
            helpMenu();
        } else if (strcmp(command, "home") == 0) {
            printf(RED "Anda sudah berada di menu utama.\n\n" RESET);
        } else if (strcmp(command, "exit") == 0) {
            exitProgram();
            break;

        } else if (strcmp(command, "back") == 0 || strncmp(command, "back ", 5) == 0 ||
                   strcmp(command, "forward") == 0 || strncmp(command, "forward ", 8) == 0 ||
                   strncmp(command, "openlinked ", 11) == 0) {
            printf(RED "Command ini hanya dapat digunakan saat membuka halaman web!\n\n" RESET);

        } else {
            printf(RED "Command tidak dikenali! Ketik 'help' untuk melihat daftar command.\n\n" RESET);
        }
    }
}
