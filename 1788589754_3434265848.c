#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int id;
    char *data;
} Connection;

typedef struct {
    Connection *connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager *ConnectionManagerInstance = NULL;

ConnectionManager* GetConnectionManager() {
    if (ConnectionManagerInstance == NULL) {
        ConnectionManagerInstance = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        ConnectionManagerInstance->count = 0;
    }
    return ConnectionManagerInstance;
}

Connection* CreateConnection(int id, char *data) {
    Connection *conn = (Connection*)malloc(sizeof(Connection));
    conn->id = id;
    conn->data = (char*)malloc(strlen(data) + 1);
    strcpy(conn->data, data);
    return conn;
}

void AddConnection(Connection *conn) {
    ConnectionManager *manager = GetConnectionManager();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = conn;
    }
}

void FreeConnection(Connection *conn) {
    free(conn->data);
    free(conn);
}

void FreeAllConnections() {
    ConnectionManager *manager = GetConnectionManager();
    for (int i = 0; i < manager->count; i++) {
        FreeConnection(manager->connections[i]);
    }
    manager->count = 0;
}

int main() {
    srand(time(NULL));

    ConnectionManager *manager = GetConnectionManager();

    for (int i = 0; i < 15; i++) {
        char data[20];
        snprintf(data, sizeof(data), "Connection %d", i);
        Connection *conn = CreateConnection(i, data);
        AddConnection(conn);
    }

    printf("Total connections: %d\n", manager->count);

    FreeAllConnections();

    return 0;
}