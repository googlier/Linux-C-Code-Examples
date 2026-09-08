#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* ConnectionManager_getInstance() {
    static ConnectionManager instance;
    if (instance.count == 0) {
        instance.count = 10; // Initialize with 10 connections
    }
    return &instance;
}

int ConnectionManager_getConnection() {
    ConnectionManager* manager = ConnectionManager_getInstance();
    if (manager->count > 0) {
        manager->count--;
        return manager->connections[manager->count];
    } else {
        return -1; // No available connections
    }
}

void ConnectionManager_releaseConnection(int connection) {
    ConnectionManager* manager = ConnectionManager_getInstance();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = connection;
    }
}

int main() {
    srand(time(NULL));
    int randomConnection = rand() % 100;

    int connection = ConnectionManager_getConnection();
    if (connection != -1) {
        printf("Connection %d allocated\n", connection);
    } else {
        printf("No available connections\n");
    }

    ConnectionManager_releaseConnection(randomConnection);
    printf("Connection %d released\n", randomConnection);

    return 0;
}