#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 10

typedef struct Connection {
    int id;
    struct Connection *next;
} Connection;

typedef struct ConnectionManager {
    Connection *connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager *getConnectionManager() {
    static ConnectionManager manager = {NULL, 0};
    return &manager;
}

Connection *getConnection() {
    ConnectionManager *manager = getConnectionManager();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == NULL) {
            manager->connections[i] = (Connection *)malloc(sizeof(Connection));
            manager->connections[i]->id = i;
            manager->connections[i]->next = NULL;
            return manager->connections[i];
        }
    }
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = (Connection *)malloc(sizeof(Connection));
        manager->connections[manager->count - 1]->id = manager->count - 1;
        manager->connections[manager->count - 1]->next = NULL;
        return manager->connections[manager->count - 1];
    }
    return NULL;
}

void freeConnection(Connection *conn) {
    ConnectionManager *manager = getConnectionManager();
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (manager->connections[i] == conn) {
            manager->connections[i] = NULL;
            free(conn);
            return;
        }
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 15; i++) {
        Connection *conn = getConnection();
        if (conn != NULL) {
            printf("Connection %d allocated\n", conn->id);
        } else {
            printf("No more connections available\n");
        }
    }

    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (getConnectionManager()->connections[i] != NULL) {
            freeConnection(getConnectionManager()->connections[i]);
            printf("Connection %d freed\n", i);
        }
    }

    return 0;
}