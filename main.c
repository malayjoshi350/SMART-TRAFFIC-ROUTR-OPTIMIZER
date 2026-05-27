#include <stdio.h>
#include <stdlib.h>
#include "api.h"

#define MAX 5

char *loc[] = {
    "GEHU",
    "ISBT",
    "Clement",
    "Balliwala",
    "GEU"
};

void printPath(FILE *fp, int parent[], int j)
{
    if(parent[j] == -1)
    {
        fprintf(fp, "%s", loc[j]);
        return;
    }

    printPath(fp, parent, parent[j]);

    fprintf(fp, " → %s", loc[j]);
}

int main()
{
    int src, dest;

    int dist[MAX], parent[MAX];
    int altDist[MAX], altParent[MAX];
    FILE *in = fopen("input.txt", "r");
    if(in == NULL)
    {
        printf("input.txt not found!\n");
        return 0;
    }

    fscanf(in, "%d %d", &src, &dest);
    fclose(in);
    getRoute(src, dest, dist, parent);
    getAltRoute(src, dest, altDist, altParent);
    FILE *fp = fopen("output.html", "w");
    float speed = 40.0;

    fprintf(fp,
    "<html><head><style>"
    "body{font-family:Arial;background:#f4f6f8;text-align:center;}"
    ".box{background:white;padding:20px;margin:50px auto;width:400px;border-radius:10px;box-shadow:0px 0px 10px #ccc;}"
    "h1{color:#2c3e50;}"
    ".route{color:#2980b9;font-weight:bold;font-size:18px;}"
    "p{font-size:16px;}"
    "</style></head><body>");

    fprintf(fp, "<div class='box'>");
    fprintf(fp, "<h1> Smart Traffic Route Optimizer</h1>");
    fprintf(fp, "<h3>Shortest Route</h3>");
    fprintf(fp, "<p class='route'>");
    printPath(fp, parent, dest);
    fprintf(fp, "</p>");
    fprintf(fp,
    "<p>Distance: %d km<br>Estimated Time: %.0f mins</p>",
    dist[dest],
    dist[dest] / speed *60);

    fprintf(fp, "<hr>");
    fprintf(fp, "<h3>Alternative Route</h3>");
    fprintf(fp, "<p class='route'>");
    printPath(fp, altParent, dest);
    fprintf(fp, "</p>");
    fprintf(fp,
    "<p>Distance: %d km<br>Estimated Time: %.0f mins</p>",
    altDist[dest],
    altDist[dest] / speed *60);

    fprintf(fp, "</div>");
    fprintf(fp, "</body></html>");
    fclose(fp);
    system("start output.html");

    return 0;
}