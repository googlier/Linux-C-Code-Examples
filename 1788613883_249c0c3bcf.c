#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int id;
} Connection;

typedef struct {
    Connection *connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager *get_connection_manager() {
    static ConnectionManager *instance = NULL;
    if (instance == NULL) {
        instance = (ConnectionManager *)malloc(sizeof(ConnectionManager));
        instance->count = 0;
    }
    return instance;
}

Connection *create_connection() {
    Connection *conn = (Connection *)malloc(sizeof(Connection));
    conn->id = rand() % 100;
    return conn;
}

void add_connection(Connection *conn) {
    ConnectionManager *manager = get_connection_manager();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = conn;
    } else {
        printf("Max connections reached\n");
    }
}

void free_connections() {
    ConnectionManager *manager = get_connection_manager();
    for (int i = 0; i < manager->count; i++) {
        free(manager->connections[i]);
    }
    manager->count = 0;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        Connection *conn = create_connection();
        add_connection(conn);
    }

    free_connections();

    return 0;
}