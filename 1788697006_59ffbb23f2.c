#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_CONNECTIONS 5

typedef struct Connection {
    int id;
} Connection;

typedef struct ConnectionPool {
    Connection* connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* connectionPool = NULL;

Connection* getConnection() {
    if (connectionPool->count == MAX_CONNECTIONS) {
        printf("No more connections available\n");
        return NULL;
    }

    Connection* conn = (Connection*)malloc(sizeof(Connection));
    conn->id = rand() % 1000;
    connectionPool->connections[connectionPool->count++] = conn;
    return conn;
}

void releaseConnection(Connection* conn) {
    for (int i = 0; i < connectionPool->count; i++) {
        if (connectionPool->connections[i] == conn) {
            free(conn);
            connectionPool->connections[i] = NULL;
            for (; i < connectionPool->count - 1; i++) {
                connectionPool->connections[i] = connectionPool->connections[i + 1];
            }
            connectionPool->count--;
            return;
        }
    }
    printf("Connection not found\n");
}

int main() {
    srand(time(NULL));
    connectionPool = (ConnectionPool*)malloc(sizeof(ConnectionPool));
    connectionPool->count = 0;

    Connection* conn1 = getConnection();
    printf("Got connection %d\n", conn1->id);

    Connection* conn2 = getConnection();
    printf("Got connection %d\n", conn2->id);

    releaseConnection(conn1);
    printf("Released connection %d\n", conn1->id);

    conn1 = getConnection();
    printf("Got connection %d\n", conn1->id);

    return 0;
}