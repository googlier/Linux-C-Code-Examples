#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int id;
    int data;
} Connection;

typedef struct {
    Connection connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* getConnectionPool() {
    static ConnectionPool pool;
    static int initialized = 0;
    if (!initialized) {
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            pool.connections[i].id = i;
            pool.connections[i].data = rand();
        }
        pool.count = MAX_CONNECTIONS;
        initialized = 1;
    }
    return &pool;
}

Connection* getConnection() {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count > 0) {
        pool->count--;
        return &pool->connections[pool->count];
    }
    return NULL;
}

void releaseConnection(Connection* conn) {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count] = *conn;
        pool->count++;
    }
}

int main() {
    srand(time(NULL));
    Connection* conn = getConnection();
    if (conn != NULL) {
        printf("Connection ID: %d, Data: %d\n", conn->id, conn->data);
        releaseConnection(conn);
    } else {
        printf("No available connections\n");
    }
    return 0;
}