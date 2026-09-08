#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connectionCount;
    int connections[MAX_CONNECTIONS];
} ConnectionManager;

ConnectionManager* get_connection_manager() {
    static ConnectionManager instance = {0};
    return &instance;
}

int create_connection(int id) {
    ConnectionManager* manager = get_connection_manager();
    if (manager->connectionCount >= MAX_CONNECTIONS) {
        return -1; // Max connections reached
    }
    manager->connections[manager->connectionCount++] = id;
    return 0;
}

// Problem: Implement a function that simulates the creation of network connections using the Singleton design pattern.
// The function should ensure that no more than MAX_CONNECTIONS are created.

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        int result = create_connection(i);
        if (result == -1) {
            printf("Failed to create connection %d\n", i);
        } else {
            printf("Connection %d created successfully\n", i);
        }
    }

    return 0;
}