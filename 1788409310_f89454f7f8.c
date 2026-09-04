#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton design pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int id;
    char *name;
} Connection;

typedef struct {
    Connection *connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool *connectionPool = NULL;

Connection *getConnection() {
    if (connectionPool->count == MAX_CONNECTIONS) {
        printf("Connection pool is full\n");
        return NULL;
    }

    Connection *newConnection = (Connection *)malloc(sizeof(Connection));
    newConnection->id = rand() % 100;
    newConnection->name = (char *)malloc(20 * sizeof(char));
    sprintf(newConnection->name, "Connection_%d", newConnection->id);

    connectionPool->connections[connectionPool->count++] = newConnection;
    return newConnection;
}

void releaseConnection(Connection *conn) {
    for (int i = 0; i < connectionPool->count; i++) {
        if (connectionPool->connections[i] == conn) {
            free(connectionPool->connections[i]->name);
            free(connectionPool->connections[i]);
            connectionPool->connections[i] = connectionPool->connections[--connectionPool->count];
            break;
        }
    }
}

void initConnectionPool() {
    connectionPool = (ConnectionPool *)malloc(sizeof(ConnectionPool));
    connectionPool->count = 0;
}

void freeConnectionPool() {
    for (int i = 0; i < connectionPool->count; i++) {
        free(connectionPool->connections[i]->name);
        free(connectionPool->connections[i]);
    }
    free(connectionPool);
}

int main() {
    srand(time(0));
    initConnectionPool();

    Connection *conn1 = getConnection();
    Connection *conn2 = getConnection();
    Connection *conn3 = getConnection();

    printf("Connection 1: ID=%d, Name=%s\n", conn1->id, conn1->name);
    printf("Connection 2: ID=%d, Name=%s\n", conn2->id, conn2->name);
    printf("Connection 3: ID=%d, Name=%s\n", conn3->id, conn3->name);

    releaseConnection(conn2);
    Connection *conn4 = getConnection();
    printf("Connection 4: ID=%d, Name=%s\n", conn4->id, conn4->name);

    freeConnectionPool();
    return 0;
}