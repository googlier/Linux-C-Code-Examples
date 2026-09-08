#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 5

typedef struct ConnectionManager {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* getConnectionManager() {
    static ConnectionManager instance;
    return &instance;
}

int addConnection(int id) {
    ConnectionManager* manager = getConnectionManager();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = id;
        return 1;
    }
    return 0;
}

int removeConnection(int id) {
    ConnectionManager* manager = getConnectionManager();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == id) {
            for (int j = i; j < manager->count - 1; j++) {
                manager->connections[j] = manager->connections[j + 1];
            }
            manager->count--;
            return 1;
        }
    }
    return 0;
}

void printConnections() {
    ConnectionManager* manager = getConnectionManager();
    printf("Current connections: ");
    for (int i = 0; i < manager->count; i++) {
        printf("%d ", manager->connections[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));

    for (int i = 0; i < 10; i++) {
        int id = rand() % 100;
        if (addConnection(id)) {
            printf("Connection %d added\n", id);
        } else {
            printf("Failed to add connection %d\n", id);
        }
    }

    printConnections();

    for (int i = 0; i < 5; i++) {
        int id = rand() % 100;
        if (removeConnection(id)) {
            printf("Connection %d removed\n", id);
        } else {
            printf("Failed to remove connection %d\n", id);
        }
    }

    printConnections();

    return 0;
}