#include "algorithm.h"
#include "backend.h"

#define INF 9999

int minDist(int dist[], int visited[])
{
    int min=INF,index;

    for(int i=0;i<MAX;i++)
        if(!visited[i] && dist[i]<=min)
            min=dist[i], index=i;

    return index;
}

void dijkstra(int src,int dist[],int parent[])
{
    int visited[MAX];

    for(int i=0;i<MAX;i++)
    {
        dist[i]=INF;
        visited[i]=0;
        parent[i]=-1;
    }

    dist[src]=0;

    for(int i=0;i<MAX-1;i++)
    {
        int u=minDist(dist,visited);
        visited[u]=1;

        for(int v=0;v<MAX;v++)
            if(graph[u][v] && !visited[v] &&
               dist[u]+graph[u][v]<dist[v])
            {
                dist[v]=dist[u]+graph[u][v];
                parent[v]=u;
            }
    }
}