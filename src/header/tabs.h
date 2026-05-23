#ifndef TABS_H
#define TABS_H

#include "../header/back-forward.h" 

#define TABS_MAX_AMOUNT 10

typedef struct {
    char name[10];
    char currentURL[255];
    HistoryStack backStack;    
    HistoryStack forwardStack; 
    boolean isPageOpen;
} Tab;

typedef struct {
    Tab tabs[TABS_MAX_AMOUNT];
    int activeIdx;
    int count;
    int tabCounter;
} tabManager;

/*
I.S. : tabm sembarang
F.S. : tabm terinisialisasi dengan satu tab default aktif ("Tab 1") membuka homePage
*/
void initTabs(tabManager *tabm);

/*
I.S. : tabm terdefinisi
F.S. : Menampilkan seluruh tab aktif beserta statusnya ke layar
*/
void checktab(tabManager *tabm);

/*
I.S. : tabm terdefinisi
F.S. : Membuat tab baru di tabm (jika belum penuh) dan memindahkan fokus ke tab baru tersebut
*/
void newtab(tabManager *tabm);

/*
I.S. : tabm terdefinisi
F.S. : Menutup tab yang sedang aktif dan mengalihkan fokus ke tab lainnya yang tersisa
*/
void closetab(tabManager *tabm);

/*
I.S. : tabm terdefinisi
F.S. : Mengubah fokus ke tab berikutnya (di sebelah kanan) secara siklis
*/
void nexttab(tabManager *tabm, char *steps_str);

/*
I.S. : tabm terdefinisi
F.S. : Mengubah fokus ke tab sebelumnya (di sebelah kiri) secara siklis
*/
void prevtab(tabManager *tabm, char *steps_str);

#endif