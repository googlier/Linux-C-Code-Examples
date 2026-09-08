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
    Connection *connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager *createConnectionManager() {
    ConnectionManager *manager = (ConnectionManager *)malloc(sizeof(ConnectionManager));
    manager->count = 0;
    return manager;
}

Connection *getConnection(ConnectionManager *manager) {
    if (manager->count >= MAX_CONNECTIONS) {
        return NULL;
    }
    Connection *conn = (Connection *)malloc(sizeof(Connection));
    conn->id = manager->count;
    conn->data = rand() % 100;
    manager->connections[manager->count++] = conn;
    return conn;
}

void releaseConnection(ConnectionManager *manager, Connection *conn) {
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == conn) {
            free(conn);
            for (; i < manager->count - 1; i++) {
                manager->connections[i] = manager->connections[i + 1];
            }
            manager->count--;
            return;
        }
    }
}

void printConnections(ConnectionManager *manager) {
    printf("Connections:\n");
    for (int i = 0; i < manager->count; i++) {
        printf("ID: %d, Data: %d\n", manager->connections[i]->id, manager->connections[i]->data);
    }
}

int main() {
    srand(time(NULL));
    ConnectionManager *manager = createConnectionManager();

    Connection *conn1 = getConnection(manager);
    Connection *conn2 = getConnection(manager);
    printConnections(manager);

    releaseConnection(manager, conn1);
    printConnections(manager);

    free(conn2);
    free(manager);

    return 0;
}