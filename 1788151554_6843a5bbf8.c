#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connection_id;
    int status;
} Connection;

typedef struct {
    Connection* connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* get_connection_manager() {
    static ConnectionManager manager = {0};
    return &manager;
}

void init_connection(ConnectionManager* manager, int connection_id) {
    if (manager->count < MAX_CONNECTIONS) {
        Connection* new_connection = malloc(sizeof(Connection));
        new_connection->connection_id = connection_id;
        new_connection->status = 1;
        manager->connections[manager->count++] = new_connection;
    }
}

void close_connection(ConnectionManager* manager, int connection_id) {
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i]->connection_id == connection_id) {
            manager->connections[i]->status = 0;
            free(manager->connections[i]);
            for (int j = i; j < manager->count - 1; j++) {
                manager->connections[j] = manager->connections[j + 1];
            }
            manager->count--;
            return;
        }
    }
}

int main() {
    srand(time(NULL));
    ConnectionManager* manager = get_connection_manager();
    int connection_id = rand() % 100;
    init_connection(manager, connection_id);
    printf("Connection %d initialized\n", connection_id);
    close_connection(manager, connection_id);
    printf("Connection %d closed\n", connection_id);
    return 0;
}