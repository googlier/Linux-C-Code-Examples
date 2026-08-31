#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager *get_connection_manager() {
    static ConnectionManager manager = {{0}, 0};
    return &manager;
}

int get_connection() {
    ConnectionManager *manager = get_connection_manager();
    if (manager->count >= MAX_CONNECTIONS) {
        return -1; // No more connections available
    }
    int connection = rand() % 100;
    manager->connections[manager->count++] = connection;
    return connection;
}

void release_connection(int connection) {
    ConnectionManager *manager = get_connection_manager();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == connection) {
            manager->connections[i] = manager->connections[--manager->count];
            return;
        }
    }
}

int main() {
    srand(time(NULL));
    int connection1 = get_connection();
    printf("Connection 1: %d\n", connection1);
    release_connection(connection1);
    int connection2 = get_connection();
    printf("Connection 2: %d\n", connection2);
    return 0;
}