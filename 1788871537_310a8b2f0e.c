#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* get_connection_manager() {
    static ConnectionManager manager = { {0}, 0 };
    return &manager;
}

int acquire_connection() {
    ConnectionManager* manager = get_connection_manager();
    if (manager->count >= MAX_CONNECTIONS) {
        return -1; // No available connections
    }
    manager->connections[manager->count++] = 1;
    return manager->count - 1;
}

void release_connection(int id) {
    ConnectionManager* manager = get_connection_manager();
    if (id >= manager->count || manager->connections[id] == 0) {
        return; // Invalid connection ID
    }
    manager->connections[id] = 0;
    manager->count--;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        int id = acquire_connection();
        if (id == -1) {
            printf("No available connections\n");
        } else {
            printf("Acquired connection ID: %d\n", id);
            if (rand() % 2 == 0) {
                release_connection(id);
                printf("Released connection ID: %d\n", id);
            }
        }
    }

    return 0;
}