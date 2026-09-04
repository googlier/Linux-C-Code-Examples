#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int id;
} Connection;

typedef struct {
    Connection *connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool *connectionPool = NULL;

Connection* getConnection() {
    if (connectionPool == NULL) {
        connectionPool = (ConnectionPool *)malloc(sizeof(ConnectionPool));
        connectionPool->count = 0;
    }

    if (connectionPool->count < MAX_CONNECTIONS) {
        Connection *conn = (Connection *)malloc(sizeof(Connection));
        conn->id = rand() % 1000; // Random ID
        connectionPool->connections[connectionPool->count++] = conn;
        return conn;
    }

    return NULL;
}

void releaseConnection(Connection *conn) {
    for (int i = 0; i < connectionPool->count; i++) {
        if (connectionPool->connections[i] == conn) {
            free(conn);
            connectionPool->connections[i] = connectionPool->connections[connectionPool->count - 1];
            connectionPool->count--;
            return;
        }
    }
}

void destroyConnectionPool() {
    for (int i = 0; i < connectionPool->count; i++) {
        free(connectionPool->connections[i]);
    }
    free(connectionPool);
    connectionPool = NULL;
}

int main() {
    srand(time(NULL));

    Connection *conn1 = getConnection();
    Connection *conn2 = getConnection();

    printf("Connection IDs: %d, %d\n", conn1->id, conn2->id);

    releaseConnection(conn1);
    releaseConnection(conn2);

    destroyConnectionPool();

    return 0;
}