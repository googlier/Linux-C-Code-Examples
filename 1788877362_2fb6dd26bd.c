#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int id;
    int used;
} Connection;

Connection *connections[MAX_CONNECTIONS];

Connection *getConnection() {
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (!connections[i]->used) {
            connections[i]->used = 1;
            return connections[i];
        }
    }
    return NULL;
}

void releaseConnection(Connection *conn) {
    conn->used = 0;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        connections[i] = malloc(sizeof(Connection));
        connections[i]->id = i;
        connections[i]->used = 0;
    }

    int totalConnections = 10;
    for (int i = 0; i < totalConnections; i++) {
        Connection *conn = getConnection();
        if (conn) {
            printf("Connection %d acquired\n", conn->id);
        } else {
            printf("No available connections\n");
        }
    }

    for (int i = 0; i < totalConnections; i++) {
        Connection *conn = getConnection();
        if (conn) {
            releaseConnection(conn);
            printf("Connection %d released\n", conn->id);
        }
    }

    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        free(connections[i]);
    }

    return 0;
}