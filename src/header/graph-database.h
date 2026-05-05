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

void createWebGraph(WebGraph *G, WebDatabase DB);
void addEdge(WebGraph *G, int idSumber, int idTujuan);
void graphRelation(WebGraph *G);

#endif