#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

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
        connectionPool = (ConnectionPool*)malloc(sizeof(ConnectionPool));
        connectionPool->count = 0;
    }
    if (connectionPool->count < MAX_CONNECTIONS) {
        Connection *conn = (Connection*)malloc(sizeof(Connection));
        conn->id = connectionPool->count + 1;
        connectionPool->connections[connectionPool->count++] = conn;
        return conn;
    } else {
        return NULL;
    }
}

void releaseConnection(Connection *conn) {
    for (int i = 0; i < connectionPool->count; i++) {
        if (connectionPool->connections[i] == conn) {
            free(conn);
            connectionPool->connections[i] = NULL;
            for (int j = i; j < connectionPool->count - 1; j++) {
                connectionPool->connections[j] = connectionPool->connections[j + 1];
            }
            connectionPool->count--;
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    Connection *conn1 = getConnection();
    if (conn1 != NULL) {
        printf("Connection %d obtained\n", conn1->id);
    } else {
        printf("No available connections\n");
    }

    Connection *conn2 = getConnection();
    if (conn2 != NULL) {
        printf("Connection %d obtained\n", conn2->id);
    } else {
        printf("No available connections\n");
    }

    releaseConnection(conn1);
    printf("Connection %d released\n", conn1->id);

    Connection *conn3 = getConnection();
    if (conn3 != NULL) {
        printf("Connection %d obtained\n", conn3->id);
    } else {
        printf("No available connections\n");
    }

    free(connectionPool);
    return 0;
}