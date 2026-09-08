#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* getInstance() {
    static ConnectionManager instance;
    if (instance.count == 0) {
        srand(time(NULL));
        instance.count = 1;
    }
    return &instance;
}

void connect(ConnectionManager* manager, int id) {
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = id;
        printf("Connected: %d\n", id);
    } else {
        printf("Max connections reached\n");
    }
}

void disconnect(ConnectionManager* manager, int id) {
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == id) {
            manager->connections[i] = manager->connections[manager->count - 1];
            manager->count--;
            printf("Disconnected: %d\n", id);
            return;
        }
    }
    printf("Connection not found: %d\n", id);
}

int main() {
    ConnectionManager* manager = getInstance();
    connect(manager, 1);
    connect(manager, 2);
    connect(manager, 3);
    disconnect(manager, 2);
    connect(manager, 4);
    connect(manager, 5);
    connect(manager, 6);
    return 0;
}