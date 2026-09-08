#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int id;
} Connection;

typedef struct {
    Connection* connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* ConnectionPoolSingleton() {
    static ConnectionPool pool = {0};
    return &pool;
}

int GetConnection(ConnectionPool* pool) {
    if (pool->count < MAX_CONNECTIONS) {
        Connection* conn = (Connection*)malloc(sizeof(Connection));
        conn->id = rand() % 100;
        pool->connections[pool->count++] = conn;
        return conn->id;
    }
    return -1;
}

void FreeConnection(ConnectionPool* pool, int id) {
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i]->id == id) {
            free(pool->connections[i]);
            for (; i < pool->count - 1; i++) {
                pool->connections[i] = pool->connections[i + 1];
            }
            pool->count--;
            return;
        }
    }
}

int main() {
    srand(time(0));
    ConnectionPool* pool = ConnectionPoolSingleton();
    int conn1 = GetConnection(pool);
    printf("Connection ID: %d\n", conn1);
    FreeConnection(pool, conn1);
    return 0;
}