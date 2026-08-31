#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
#define MAX_CONNECTIONS 5

typedef struct {
    int connection_id;
    char *data;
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
    }
    return manager;
}

Connection* create_connection(int id, char *data) {
    Connection *conn = (Connection*)malloc(sizeof(Connection));
    conn->connection_id = id;
    conn->data = data;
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

void print_connections() {
    ConnectionManager *manager = get_connection_manager();
    for (int i = 0; i < manager->count; i++) {
        printf("Connection ID: %d, Data: %s\n", manager->connections[i]->connection_id, manager->connections[i]->data);
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        int id = rand() % 100;
        char data[50];
        sprintf(data, "Data_%d", id);
        add_connection(create_connection(id, data));
    }

    print_connections();

    return 0;
}