#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* getConnectionPool() {
    static ConnectionPool pool;
    if(pool.count == 0) {
        srand(time(0));
        for(int i = 0; i < MAX_CONNECTIONS; i++) {
            pool.connections[i] = rand() % 100;
            pool.count++;
        }
    }
    return &pool;
}

int getConnection() {
    ConnectionPool* pool = getConnectionPool();
    if(pool->count > 0) {
        int connection = pool->connections[pool->count - 1];
        pool->count--;
        return connection;
    }
    return -1;
}

void releaseConnection(int connection) {
    ConnectionPool* pool = getConnectionPool();
    if(pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count] = connection;
        pool->count++;
    }
}

int main() {
    for(int i = 0; i < 15; i++) {
        int conn = getConnection();
        if(conn != -1) {
            printf("Got connection %d\n", conn);
            releaseConnection(conn);
        } else {
            printf("No available connections\n");
        }
    }
    return 0;
}