#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int *connections;
    int count;
} ConnectionManager;

ConnectionManager* getConnectionManager() {
    static ConnectionManager manager = {NULL, 0};
    if (manager.connections == NULL) {
        manager.connections = (int*)malloc(MAX_CONNECTIONS * sizeof(int));
    }
    return &manager;
}

int allocateConnection() {
    ConnectionManager *manager = getConnectionManager();
    if (manager->count >= MAX_CONNECTIONS) {
        printf("Connection limit reached\n");
        return -1;
    }
    manager->connections[manager->count++] = rand() % 1000;
    return manager->connections[manager->count - 1];
}

void freeConnection(int id) {
    ConnectionManager *manager = getConnectionManager();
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
    int id1 = allocateConnection();
    int id2 = allocateConnection();
    int id3 = allocateConnection();
    int id4 = allocateConnection();
    int id5 = allocateConnection();
    int id6 = allocateConnection();

    freeConnection(id3);
    freeConnection(id5);

    int id7 = allocateConnection();

    printf("Allocated IDs: %d, %d, %d, %d, %d\n", id1, id2, id4, id6, id7);

    freeConnection(id1);
    freeConnection(id2);
    freeConnection(id4);
    freeConnection(id6);
    freeConnection(id7);

    return 0;
}