#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct Connection {
    int id;
} Connection;

typedef struct ConnectionPool {
    Connection connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* ConnectionPool_getInstance() {
    static ConnectionPool instance;
    static int initialized = 0;
    if (!initialized) {
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            instance.connections[i].id = i + 1;
        }
        instance.count = MAX_CONNECTIONS;
        initialized = 1;
    }
    return &instance;
}

Connection* ConnectionPool_getConnection() {
    ConnectionPool* pool = ConnectionPool_getInstance();
    if (pool->count > 0) {
        Connection* conn = &pool->connections[pool->count - 1];
        pool->count--;
        return conn;
    }
    return NULL;
}

void ConnectionPool_releaseConnection(Connection* conn) {
    ConnectionPool* pool = ConnectionPool_getInstance();
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count] = *conn;
        pool->count++;
    }
}

int main() {
    srand(time(NULL));
    Connection* conn = ConnectionPool_getConnection();
    if (conn != NULL) {
        printf("Connection ID: %d\n", conn->id);
        ConnectionPool_releaseConnection(conn);
    } else {
        printf("No connections available\n");
    }
    return 0;
}