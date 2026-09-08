#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager *get_connection_manager() {
    static ConnectionManager instance;
    static int initialized = 0;
    if (!initialized) {
        instance.count = 0;
        initialized = 1;
    }
    return &instance;
}

int allocate_connection() {
    ConnectionManager *manager = get_connection_manager();
    if (manager->count >= MAX_CONNECTIONS) {
        printf("No more connections available\n");
        return -1;
    }
    manager->connections[manager->count++] = rand() % 1000;
    return manager->connections[manager->count - 1];
}

void free_connection(int id) {
    ConnectionManager *manager = get_connection_manager();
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

int main() {
    srand(time(NULL));
    int id1 = allocate_connection();
    int id2 = allocate_connection();
    printf("Allocated connections: %d, %d\n", id1, id2);
    free_connection(id1);
    printf("Connection %d freed\n", id1);
    int id3 = allocate_connection();
    printf("Allocated connection: %d\n", id3);
    return 0;
}