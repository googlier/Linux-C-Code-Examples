#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct Connection {
    int id;
    struct Connection* next;
} Connection;

typedef struct ConnectionManager {
    Connection* connections[MAX_CONNECTIONS];
} ConnectionManager;

ConnectionManager* connectionManager = NULL;

Connection* createConnection(int id) {
    Connection* conn = (Connection*)malloc(sizeof(Connection));
    conn->id = id;
    conn->next = NULL;
    return conn;
}

ConnectionManager* getConnectionManager() {
    if (connectionManager == NULL) {
        connectionManager = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            connectionManager->connections[i] = NULL;
        }
    }
    return connectionManager;
}

int getConnectionId() {
    srand(time(NULL));
    return rand() % MAX_CONNECTIONS;
}

void connect() {
    ConnectionManager* manager = getConnectionManager();
    int id = getConnectionId();
    Connection* conn = createConnection(id);
    if (manager->connections[id] != NULL) {
        Connection* temp = manager->connections[id];
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = conn;
    } else {
        manager->connections[id] = conn;
    }
}

void disconnect() {
    ConnectionManager* manager = getConnectionManager();
    int id = getConnectionId();
    Connection* conn = manager->connections[id];
    if (conn != NULL) {
        if (conn->next != NULL) {
            manager->connections[id] = conn->next;
            free(conn);
        } else {
            manager->connections[id] = NULL;
            free(conn);
        }
    }
}

int main() {
    for (int i = 0; i < 10; i++) {
        connect();
    }
    for (int i = 0; i < 5; i++) {
        disconnect();
    }
    return 0;
}