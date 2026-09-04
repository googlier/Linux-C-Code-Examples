#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} DatabaseConnectionPool;

DatabaseConnectionPool* getInstance() {
    static DatabaseConnectionPool instance;
    static int initialized = 0;

    if (!initialized) {
        instance.count = 0;
        initialized = 1;
    }

    return &instance;
}

void connectToDatabase(int connectionId) {
    DatabaseConnectionPool* pool = getInstance();
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = connectionId;
        printf("Connected to database with ID: %d\n", connectionId);
    } else {
        printf("No more connections available\n");
    }
}

void disconnectFromDatabase(int connectionId) {
    DatabaseConnectionPool* pool = getInstance();
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == connectionId) {
            pool->connections[i] = pool->connections[--pool->count];
            printf("Disconnected from database with ID: %d\n", connectionId);
            return;
        }
    }
    printf("Connection ID %d not found\n", connectionId);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 15; i++) {
        connectToDatabase(rand() % 100);
    }

    for (int i = 0; i < 5; i++) {
        disconnectFromDatabase(rand() % 100);
    }

    return 0;
}