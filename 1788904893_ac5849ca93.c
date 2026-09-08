#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* get_connection_manager() {
    static ConnectionManager manager;
    if (manager.count == 0) {
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            manager.connections[i] = -1; // -1 indicates unused connection
        }
        manager.count = 0;
    }
    return &manager;
}

int allocate_connection(int id) {
    ConnectionManager* manager = get_connection_manager();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = id;
        return 1;
    }
    return 0;
}

void free_connection(int id) {
    ConnectionManager* manager = get_connection_manager();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == id) {
            manager->connections[i] = -1;
            return;
        }
    }
}

int main() {
    srand(time(NULL));
    int ids[] = {1, 2, 3, 4, 5};
    for (int i = 0; i < 5; i++) {
        if (allocate_connection(ids[i])) {
            printf("Connection %d allocated\n", ids[i]);
        } else {
            printf("Connection %d allocation failed\n", ids[i]);
        }
    }
    for (int i = 0; i < 5; i++) {
        free_connection(ids[i]);
        printf("Connection %d freed\n", ids[i]);
    }
    return 0;
}