#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* get_connection_manager() {
    static ConnectionManager instance;
    if (instance.count >= MAX_CONNECTIONS) {
        printf("Max connections reached\n");
        return NULL;
    }
    instance.connections[instance.count++] = rand() % 100;
    return &instance;
}

int main() {
    srand(time(0));
    ConnectionManager* manager = get_connection_manager();
    if (manager) {
        printf("Connection established with ID: %d\n", manager->connections[manager->count - 1]);
    }
    return 0;
}