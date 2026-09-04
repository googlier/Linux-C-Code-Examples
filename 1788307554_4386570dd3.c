#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
    int *neighbors;
    int neighbor_count;
} Node;

typedef struct {
    Node *nodes;
    int size;
} Graph;

void initializeGraph(Graph *g, int size) {
    g->size = size;
    g->nodes = (Node *)malloc(size * sizeof(Node));
    for (int i = 0; i < size; i++) {
        g->nodes[i].value = i;
        g->nodes[i].neighbors = NULL;
        g->nodes[i].neighbor_count = 0;
    }
}

void addEdge(Graph *g, int src, int dest) {
    if (src < 0 || src >= g->size || dest < 0 || dest >= g->size) return;

    g->nodes[src].neighbor_count++;
    g->nodes[src].neighbors = (int *)realloc(g->nodes[src].neighbors, g->nodes[src].neighbor_count * sizeof(int));
    g->nodes[src].neighbors[g->nodes[src].neighbor_count - 1] = dest;
}

void printGraph(Graph *g) {
    for (int i = 0; i < g->size; i++) {
        printf("Node %d: ", g->nodes[i].value);
        for (int j = 0; j < g->nodes[i].neighbor_count; j++) {
            printf("%d ", g->nodes[i].neighbors[j]);
        }
        printf("\n");
    }
}

void dfs(Node *node, int *visited) {
    if (node == NULL || visited[node->value] == 1) return;

    visited[node->value] = 1;
    printf("%d ", node->value);

    for (int i = 0; i < node->neighbor_count; i++) {
        dfs(&g->nodes[node->neighbors[i]], visited);
    }
}

int main() {
    srand(time(NULL));
    Graph g;
    initializeGraph(&g, ARRAY_SIZE);

    for (int i = 0; i < g.size; i++) {
        for (int j = 0; j < g.size; j++) {
            if (i != j && rand() % 2 == 0) {
                addEdge(&g, i, j);
            }
        }
    }

    printGraph(&g);

    int visited[ARRAY_SIZE] = {0};
    printf("DFS Traversal: ");
    dfs(&g.nodes[0], visited);
    printf("\n");

    for (int i = 0; i < g.size; i++) {
        free(g.nodes[i].neighbors);
    }
    free(g.nodes);

    return 0;
}