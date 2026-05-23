#ifndef GRAPH_DATABASE_H
#define GRAPH_DATABASE_H

#include "../header/boolean.h"
#include "../header/database.h"

#define MAX_WEB_PAGES 100

typedef struct WebGraph {
    WebPage nodes[MAX_WEB_PAGES];
    boolean edges[MAX_WEB_PAGES][MAX_WEB_PAGES];
    int nodeCount;
    int activeNodeId; 
} WebGraph;

/*
I.S. : G sembarang, DB terdefinisi
F.S. : G terdefinisi dengan memuat semua halaman dari DB dan tanpa relasi (edge)
*/
void createWebGraph(WebGraph *G, WebDatabase DB);

/*
I.S. : G terdefinisi, idSumber dan idTujuan valid
F.S. : Terbentuk relasi (edge) dari idSumber menuju idTujuan di G
*/
void addEdge(WebGraph *G, int idSumber, int idTujuan);

/*
I.S. : G terdefinisi
F.S. : Menampilkan relasi antar-halaman web yang ada di G ke layar
*/
void graphRelation(WebGraph *G);

#endif