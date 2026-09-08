#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int id;
    int connected;
} Connection;

typedef struct {
    Connection connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* ConnectionManagerGetInstance() {
    static ConnectionManager instance;
    static int initialized = 0;
    if (!initialized) {
        instance.count = 0;
        initialized = 1;
    }
    return &instance;
}

int ConnectionManagerAddConnection(int id) {
    ConnectionManager* manager = ConnectionManagerGetInstance();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count].id = id;
        manager->connections[manager->count].connected = 1;
        manager->count++;
        return 1;
    }
    return 0;
}

int ConnectionManagerRemoveConnection(int id) {
    ConnectionManager* manager = ConnectionManagerGetInstance();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i].id == id) {
            manager->connections[i].connected = 0;
            for (int j = i; j < manager->count - 1; j++) {
                manager->connections[j] = manager->connections[j + 1];
            }
            manager->count--;
            return 1;
        }
    }
    return 0;
}

// Problem: Implement a simple connection manager using the Singleton design pattern. The manager should support adding and removing connections. Connections are represented by an integer ID. The maximum number of connections is defined by MAX_CONNECTIONS. The manager should prevent adding more than MAX_CONNECTIONS connections.

int main() {
    srand(time(NULL));
    int ids[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
    int num_ids = sizeof(ids) / sizeof(ids[0]);

    for (int i = 0; i < num_ids; i++) {
        if (ConnectionManagerAddConnection(ids[i])) {
            printf("Connection %d added\n", ids[i]);
        } else {
            printf("Connection %d rejected\n", ids[i]);
        }
    }

    for (int i = 0; i < num_ids; i++) {
        if (ConnectionManagerRemoveConnection(ids[i])) {
            printf("Connection %d removed\n", ids[i]);
        } else {
            printf("Connection %d not found\n", ids[i]);
        }
    }

    return 0;
}