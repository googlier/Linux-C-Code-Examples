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
    Connection* connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* connectionPool = NULL;

Connection* getConnection() {
    if (connectionPool == NULL) {
        connectionPool = (ConnectionPool*)malloc(sizeof(ConnectionPool));
        connectionPool->count = 0;
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            connectionPool->connections[i] = NULL;
        }
    }

    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (connectionPool->connections[i] == NULL) {
            connectionPool->connections[i] = (Connection*)malloc(sizeof(Connection));
            connectionPool->connections[i]->id = i;
            connectionPool->connections[i]->data = rand() % 100;
            connectionPool->count++;
            return connectionPool->connections[i];
        }
    }

    return NULL;
}

void releaseConnection(Connection* conn) {
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (connectionPool->connections[i] == conn) {
            connectionPool->connections[i] = NULL;
            connectionPool->count--;
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 15; i++) {
        Connection* conn = getConnection();
        if (conn != NULL) {
            printf("Connection %d: Data = %d\n", conn->id, conn->data);
            releaseConnection(conn);
        } else {
            printf("No available connections\n");
        }
    }

    return 0;
}