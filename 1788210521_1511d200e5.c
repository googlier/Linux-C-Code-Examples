#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int id;
    int connected;
} Connection;

Connection* ConnectionManager[MAX_CONNECTIONS];
int connectionCount = 0;

Connection* ConnectionManager_GetConnection() {
    if (connectionCount < MAX_CONNECTIONS) {
        Connection* conn = (Connection*)malloc(sizeof(Connection));
        conn->id = connectionCount;
        conn->connected = 1;
        ConnectionManager[connectionCount++] = conn;
        return conn;
    }
    return NULL;
}

void ConnectionManager_FreeConnection(Connection* conn) {
    if (conn) {
        conn->connected = 0;
        for (int i = 0; i < connectionCount; i++) {
            if (ConnectionManager[i] == conn) {
                ConnectionManager[i] = NULL;
                free(conn);
                connectionCount--;
                break;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int numConnections = rand() % MAX_CONNECTIONS + 1;

    for (int i = 0; i < numConnections; i++) {
        Connection* conn = ConnectionManager_GetConnection();
        if (conn) {
            printf("Connection %d created\n", conn->id);
        } else {
            printf("No available connections\n");
            break;
        }
    }

    for (int i = 0; i < connectionCount; i++) {
        if (ConnectionManager[i]) {
            ConnectionManager_FreeConnection(ConnectionManager[i]);
        }
    }

    return 0;
}