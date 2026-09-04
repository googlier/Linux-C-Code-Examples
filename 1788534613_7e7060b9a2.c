#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int id;
    int status;
} Connection;

typedef struct {
    Connection *connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* get_connection_manager() {
    static ConnectionManager *manager = NULL;
    if (manager == NULL) {
        manager = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        manager->count = 0;
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            manager->connections[i] = NULL;
        }
    }
    return manager;
}

Connection* get_connection(int id) {
    ConnectionManager *manager = get_connection_manager();
    if (manager->count >= MAX_CONNECTIONS) {
        return NULL;
    }
    Connection *conn = (Connection*)malloc(sizeof(Connection));
    conn->id = id;
    conn->status = 1;
    manager->connections[manager->count++] = conn;
    return conn;
}

void release_connection(Connection *conn) {
    ConnectionManager *manager = get_connection_manager();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == conn) {
            manager->connections[i] = NULL;
            free(conn);
            break;
        }
    }
    manager->count--;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 20; i++) {
        Connection *conn = get_connection(rand() % 100);
        if (conn != NULL) {
            printf("Connection %d acquired\n", conn->id);
            release_connection(conn);
        } else {
            printf("No available connections\n");
        }
    }

    return 0;
}