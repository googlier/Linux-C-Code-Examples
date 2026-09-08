#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int value;
} Node;

typedef struct {
    Node **nodes;
    int count;
    int size;
} Pool;

Pool *pool_create(int initial_size) {
    Pool *pool = (Pool *)malloc(sizeof(Pool));
    pool->nodes = (Node **)malloc(initial_size * sizeof(Node *));
    pool->count = 0;
    pool->size = initial_size;
    return pool;
}

void pool_add(Pool *pool, Node *node) {
    if (pool->count == pool->size) {
        pool->size *= 2;
        pool->nodes = (Node **)realloc(pool->nodes, pool->size * sizeof(Node *));
    }
    pool->nodes[pool->count++] = node;
}

Node *pool_get(Pool *pool) {
    if (pool->count == 0) {
        return NULL;
    }
    return pool->nodes[--pool->count];
}

void pool_destroy(Pool *pool) {
    for (int i = 0; i < pool->count; i++) {
        free(pool->nodes[i]);
    }
    free(pool->nodes);
    free(pool);
}

int main() {
    Pool *pool = pool_create(10);
    Node *node1 = (Node *)malloc(sizeof(Node));
    node1->value = 1;
    Node *node2 = (Node *)malloc(sizeof(Node));
    node2->value = 2;

    pool_add(pool, node1);
    pool_add(pool, node2);

    Node *node = pool_get(pool);
    printf("Value: %d\n", node->value);

    node = pool_get(pool);
    printf("Value: %d\n", node->value);

    pool_destroy(pool);
    return 0;
}