#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int id;
    int connectionCount;
} Connection;

typedef struct {
    Connection* connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* manager = NULL;

ConnectionManager* getConnectionManager() {
    if (manager == NULL) {
        manager = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        manager->count = 0;
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            manager->connections[i] = NULL;
        }
    }
    return manager;
}

Connection* getConnection() {
    ConnectionManager* mgr = getConnectionManager();
    if (mgr->count < MAX_CONNECTIONS) {
        Connection* conn = (Connection*)malloc(sizeof(Connection));
        conn->id = mgr->count + 1;
        conn->connectionCount = rand() % 100;
        mgr->connections[mgr->count++] = conn;
        return conn;
    }
    return NULL;
}

void freeConnection(Connection* conn) {
    ConnectionManager* mgr = getConnectionManager();
    for (int i = 0; i < mgr->count; i++) {
        if (mgr->connections[i] == conn) {
            mgr->connections[i] = NULL;
            free(conn);
            mgr->count--;
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 5; i++) {
        Connection* conn = getConnection();
        if (conn != NULL) {
            printf("Connection ID: %d, Connection Count: %d\n", conn->id, conn->connectionCount);
        } else {
            printf("No available connections\n");
        }
    }
    for (int i = 0; i < 3; i++) {
        if (i < 5) {
            Connection* conn = getConnection();
            if (conn != NULL) {
                freeConnection(conn);
                printf("Freed Connection ID: %d\n", conn->id);
            }
        }
    }
    return 0;
}