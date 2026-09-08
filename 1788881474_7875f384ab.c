#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager *ConnectionManagerGetInstance() {
    static ConnectionManager instance;
    static int initialized = 0;
    if (!initialized) {
        instance.count = 0;
        initialized = 1;
    }
    return &instance;
}

int AllocateConnection() {
    ConnectionManager *manager = ConnectionManagerGetInstance();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = 1;
        return 1;
    }
    return 0;
}

void FreeConnection() {
    ConnectionManager *manager = ConnectionManagerGetInstance();
    if (manager->count > 0) {
        manager->connections[--manager->count] = 0;
    }
}

int main() {
    srand(time(0));

    for (int i = 0; i < 20; i++) {
        if (AllocateConnection()) {
            printf("Connection %d allocated\n", i + 1);
        } else {
            printf("Failed to allocate connection %d\n", i + 1);
        }
    }

    for (int i = 0; i < 10; i++) {
        FreeConnection();
        printf("Connection %d freed\n", i + 1);
    }

    return 0;
}