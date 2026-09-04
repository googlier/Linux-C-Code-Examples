#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* ConnectionManager_getInstance() {
    static ConnectionManager instance;
    static int initialized = 0;
    if (!initialized) {
        instance.count = 0;
        initialized = 1;
    }
    return &instance;
}

int ConnectionManager_addConnection(int id) {
    ConnectionManager* instance = ConnectionManager_getInstance();
    if (instance->count < MAX_CONNECTIONS) {
        instance->connections[instance->count++] = id;
        return 1;
    }
    return 0;
}

int ConnectionManager_removeConnection(int id) {
    ConnectionManager* instance = ConnectionManager_getInstance();
    for (int i = 0; i < instance->count; i++) {
        if (instance->connections[i] == id) {
            for (int j = i; j < instance->count - 1; j++) {
                instance->connections[j] = instance->connections[j + 1];
            }
            instance->count--;
            return 1;
        }
    }
    return 0;
}

int main() {
    srand(time(0));
    int ids[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int n = sizeof(ids) / sizeof(ids[0]);

    for (int i = 0; i < n; i++) {
        if (!ConnectionManager_addConnection(ids[i])) {
            printf("Failed to add connection %d\n", ids[i]);
        }
    }

    for (int i = 0; i < n; i++) {
        if (!ConnectionManager_removeConnection(ids[i])) {
            printf("Failed to remove connection %d\n", ids[i]);
        }
    }

    return 0;
}