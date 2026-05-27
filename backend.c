#include "backend.h"
#include <stdio.h>

int graph[MAX][MAX];

void createGraph()
{
    FILE *fp = fopen("dataset.txt", "r");

    int u, v, w;

    for(int i=0;i<MAX;i++)
    {
        for(int j=0;j<MAX;j++)
        {
            if(i==j)
                graph[i][j]=0;
            else
                graph[i][j]=9999;
        }
    }

    while(fscanf(fp,"%d %d %d",&u,&v,&w)!=EOF)
    {
        graph[u][v]=w;
        graph[v][u]=w;
    }

    fclose(fp);
}
    

void updateTraffic(int level)
{
    if(level==2)
    {
        graph[1][3]+=3;
        graph[3][1]+=3;
    }
}