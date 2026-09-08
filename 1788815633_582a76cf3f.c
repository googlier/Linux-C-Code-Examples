#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int id;
    int active;
} Connection;

Connection* connections[MAX_CONNECTIONS];

Connection* getConnection() {
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (!connections[i]->active) {
            connections[i]->active = 1;
            return connections[i];
        }
    }
    return NULL;
}

void releaseConnection(Connection* conn) {
    conn->active = 0;
}

int main() {
    srand(time(NULL));

    // Initialize connections
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        connections[i] = (Connection*)malloc(sizeof(Connection));
        connections[i]->id = i + 1;
        connections[i]->active = 0;
    }

    // Simulate connection usage
    for (int i = 0; i < 20; i++) {
        Connection* conn = getConnection();
        if (conn) {
            printf("Connection %d acquired\n", conn->id);
            releaseConnection(conn);
        } else {
            printf("No available connections\n");
        }
    }

    // Free connections
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        free(connections[i]);
    }

    return 0;
}