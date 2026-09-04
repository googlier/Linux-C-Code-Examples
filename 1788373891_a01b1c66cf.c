#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int id;
    int in_use;
} Connection;

typedef struct {
    Connection connections[MAX_CONNECTIONS];
    int next_id;
} ConnectionManager;

ConnectionManager *get_connection_manager() {
    static ConnectionManager *instance = NULL;
    if (instance == NULL) {
        instance = (ConnectionManager *)malloc(sizeof(ConnectionManager));
        instance->next_id = 0;
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            instance->connections[i].id = i;
            instance->connections[i].in_use = 0;
        }
    }
    return instance;
}

int allocate_connection() {
    ConnectionManager *manager = get_connection_manager();
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (!manager->connections[i].in_use) {
            manager->connections[i].in_use = 1;
            return manager->connections[i].id;
        }
    }
    return -1;
}

void free_connection(int id) {
    ConnectionManager *manager = get_connection_manager();
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (manager->connections[i].id == id) {
            manager->connections[i].in_use = 0;
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    int total_connections = 5;
    for (int i = 0; i < total_connections; i++) {
        int id = allocate_connection();
        if (id != -1) {
            printf("Allocated connection ID: %d\n", id);
        } else {
            printf("Failed to allocate connection\n");
        }
    }
    for (int i = 0; i < total_connections; i++) {
        int id = rand() % MAX_CONNECTIONS;
        free_connection(id);
        printf("Freed connection ID: %d\n", id);
    }
    return 0;
}