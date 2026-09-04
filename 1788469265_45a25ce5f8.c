#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_CONNECTIONS 10

typedef struct Connection {
    int id;
    struct Connection *next;
} Connection;

typedef struct ConnectionPool {
    Connection *head;
    int count;
} ConnectionPool;

ConnectionPool* createConnectionPool() {
    ConnectionPool *pool = (ConnectionPool*)malloc(sizeof(ConnectionPool));
    pool->head = NULL;
    pool->count = 0;
    return pool;
}

void addConnection(ConnectionPool *pool) {
    if (pool->count >= MAX_CONNECTIONS) {
        printf("Connection pool is full\n");
        return;
    }
    Connection *newConnection = (Connection*)malloc(sizeof(Connection));
    newConnection->id = pool->count + 1;
    newConnection->next = pool->head;
    pool->head = newConnection;
    pool->count++;
}

void freeConnectionPool(ConnectionPool *pool) {
    Connection *current = pool->head;
    while (current != NULL) {
        Connection *next = current->next;
        free(current);
        current = next;
    }
    free(pool);
}

int main() {
    srand(time(NULL));
    ConnectionPool *pool = createConnectionPool();
    for (int i = 0; i < 15; i++) {
        addConnection(pool);
    }
    freeConnectionPool(pool);
    return 0;
}