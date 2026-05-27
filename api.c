#include "backend.h"
#include "algorithm.h"

void getRoute(int src,int dest,int dist[],int parent[])
{
    createGraph();
    updateTraffic(2);
    dijkstra(src,dist,parent);
}

void getAltRoute(int src,int dest,int dist[],int parent[])
{
    int temp=graph[src][dest];

    graph[src][dest]=9999;
    graph[dest][src]=9999;

    dijkstra(src,dist,parent);

    graph[src][dest]=temp;
    graph[dest][src]=temp;
}