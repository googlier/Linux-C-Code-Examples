#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 100

typedef struct {
    int connection_id;
    char* data;
} Connection;

typedef struct {
    Connection* connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* get_connection_manager() {
    static ConnectionManager manager;
    return &manager;
}

int get_next_connection_id() {
    static int id = 0;
    return id++;
}

void add_connection(Connection* conn) {
    ConnectionManager* manager = get_connection_manager();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = conn;
    }
}

void remove_connection(int id) {
    ConnectionManager* manager = get_connection_manager();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i]->connection_id == id) {
            free(manager->connections[i]->data);
            free(manager->connections[i]);
            for (int j = i; j < manager->count - 1; j++) {
                manager->connections[j] = manager->connections[j + 1];
            }
            manager->count--;
            break;
        }
    }
}

// Problem: Implement a simple TCP server that accepts connections and manages them using a Singleton pattern

int main() {
    srand(time(NULL));

    // Simulate accepting connections
    for (int i = 0; i < 5; i++) {
        Connection* conn = (Connection*)malloc(sizeof(Connection));
        conn->connection_id = get_next_connection_id();
        conn->data = (char*)malloc(20 * sizeof(char));
        sprintf(conn->data, "Connection %d", conn->connection_id);
        add_connection(conn);
        printf("Accepted connection %d\n", conn->connection_id);
    }

    // Simulate removing a connection
    int id_to_remove = rand() % 5;
    remove_connection(id_to_remove);
    printf("Removed connection %d\n", id_to_remove);

    // Clean up connections
    ConnectionManager* manager = get_connection_manager();
    for (int i = 0; i < manager->count; i++) {
        free(manager->connections[i]->data);
        free(manager->connections[i]);
    }

    return 0;
}