#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connection_id;
} Connection;

typedef struct {
    Connection connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* getConnectionPool() {
    static ConnectionPool pool;
    if (pool.count == 0) {
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            pool.connections[i].connection_id = i + 1;
        }
        pool.count = MAX_CONNECTIONS;
    }
    return &pool;
}

Connection getConnection() {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count > 0) {
        Connection conn = pool->connections[--pool->count];
        return conn;
    } else {
        fprintf(stderr, "No available connections\n");
        exit(1);
    }
}

void releaseConnection(Connection conn) {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = conn;
    } else {
        fprintf(stderr, "Connection pool is full\n");
        exit(1);
    }
}

// Problem: Implement a simple web server that handles GET requests and serves a static file
int main() {
    srand(time(NULL));

    // Simulate handling a GET request
    Connection conn = getConnection();
    printf("Connection ID: %d\n", conn.connection_id);
    releaseConnection(conn);

    return 0;
}