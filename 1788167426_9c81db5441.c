#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int id;
    int status;
} Connection;

typedef struct {
    Connection connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* getConnectionPool() {
    static ConnectionPool pool;
    static int initialized = 0;
    if (!initialized) {
        pool.count = 0;
        initialized = 1;
    }
    return &pool;
}

Connection* getConnection() {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count >= MAX_CONNECTIONS) {
        return NULL;
    }
    Connection* conn = &pool->connections[pool->count++];
    conn->id = pool->count;
    conn->status = 1;
    return conn;
}

void releaseConnection(Connection* conn) {
    if (conn->status == 0) {
        return;
    }
    conn->status = 0;
}

int main() {
    srand(time(NULL));

    Connection* conn1 = getConnection();
    if (conn1) {
        printf("Connection ID: %d\n", conn1->id);
    } else {
        printf("No available connections\n");
    }

    // Simulate using the connection
    // ...

    releaseConnection(conn1);

    return 0;
}