#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* getConnectionManager() {
    static ConnectionManager instance;
    static int initialized = 0;
    if (!initialized) {
        instance.count = 0;
        initialized = 1;
    }
    return &instance;
}

int allocateConnection(int id) {
    ConnectionManager *manager = getConnectionManager();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = id;
        return 0;
    }
    return -1;
}

void releaseConnection(int id) {
    ConnectionManager *manager = getConnectionManager();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == id) {
            manager->connections[i] = manager->connections[manager->count - 1];
            manager->count--;
            return;
        }
    }
}

int main() {
    srand(time(NULL));

    int id = rand() % 100;
    if (allocateConnection(id) == 0) {
        printf("Connection %d allocated\n", id);
    } else {
        printf("Failed to allocate connection\n");
    }

    releaseConnection(id);
    printf("Connection %d released\n", id);

    return 0;
}