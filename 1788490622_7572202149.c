#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 100

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* getConnectionManager() {
    static ConnectionManager manager;
    return &manager;
}

void connect(ConnectionManager* manager, int connectionId) {
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = connectionId;
        printf("Connection %d established\n", connectionId);
    } else {
        printf("Max connections reached\n");
    }
}

void disconnect(ConnectionManager* manager, int connectionId) {
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == connectionId) {
            for (int j = i; j < manager->count - 1; j++) {
                manager->connections[j] = manager->connections[j + 1];
            }
            manager->count--;
            printf("Connection %d disconnected\n", connectionId);
            return;
        }
    }
    printf("Connection %d not found\n", connectionId);
}

int main() {
    srand(time(NULL));
    ConnectionManager* manager = getConnectionManager();

    for (int i = 0; i < 150; i++) {
        if (rand() % 2 == 0) {
            connect(manager, i);
        } else {
            disconnect(manager, i);
        }
    }

    return 0;
}