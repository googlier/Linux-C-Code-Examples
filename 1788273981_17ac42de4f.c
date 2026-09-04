#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* connectionManager = NULL;

ConnectionManager* get_connection_manager() {
    if (connectionManager == NULL) {
        connectionManager = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        connectionManager->count = 0;
    }
    return connectionManager;
}

void add_connection(int id) {
    if (get_connection_manager()->count < MAX_CONNECTIONS) {
        get_connection_manager()->connections[get_connection_manager()->count++] = id;
    } else {
        printf("Maximum connections reached\n");
    }
}

void remove_connection(int id) {
    ConnectionManager* manager = get_connection_manager();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == id) {
            for (int j = i; j < manager->count - 1; j++) {
                manager->connections[j] = manager->connections[j + 1];
            }
            manager->count--;
            return;
        }
    }
    printf("Connection %d not found\n", id);
}

int get_connection_count() {
    return get_connection_manager()->count;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 15; i++) {
        add_connection(rand() % 100);
    }

    printf("Current connections: %d\n", get_connection_count());

    for (int i = 0; i < 5; i++) {
        remove_connection(rand() % 100);
    }

    printf("Current connections: %d\n", get_connection_count());

    return 0;
}