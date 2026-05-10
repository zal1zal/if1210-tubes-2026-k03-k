#include <stdio.h>

#include "../header/graph-database.h"

void createWebGraph(WebGraph *G, WebDatabase DB) {
    G->nodeCount = 0;
    G->activeNodeId = -1;

    for (int i = 0; i < MAX_WEB_PAGES; i++) {
        for (int j = 0; j < MAX_WEB_PAGES; j++) {
            G->edges[i][j] = false;
        }
    }
    for (int i = 0; i < DB.nEff; i++) {
        G->nodes[DB.data[i].id - 1] = DB.data[i];
        G->nodeCount++;
    }
}

void addEdge(WebGraph *G, int idSumber, int idTujuan) {
    if (idSumber > 0 && idSumber <= MAX_WEB_PAGES && idTujuan > 0 && idTujuan <= MAX_WEB_PAGES) {
        G->edges[idSumber - 1][idTujuan - 1] = true;
    }
}

void graphRelation(WebGraph *G) {
    // nanti ditambahin lagi
    addEdge(G, 1, 2); 
    addEdge(G, 2, 1);
    addEdge(G, 16, 6);
}