#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* ConnectionManagerInstance = NULL;

ConnectionManager* GetConnectionManager() {
    if (ConnectionManagerInstance == NULL) {
        ConnectionManagerInstance = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        ConnectionManagerInstance->count = 0;
    }
    return ConnectionManagerInstance;
}

int GetConnection() {
    ConnectionManager* manager = GetConnectionManager();
    if (manager->count >= MAX_CONNECTIONS) {
        return -1;
    }
    int connection = rand() % 100;
    manager->connections[manager->count++] = connection;
    return connection;
}

void FreeConnection(int connection) {
    ConnectionManager* manager = GetConnectionManager();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == connection) {
            for (int j = i; j < manager->count - 1; j++) {
                manager->connections[j] = manager->connections[j + 1];
            }
            manager->count--;
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    int connections[MAX_CONNECTIONS];
    int count = 0;

    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        int connection = GetConnection();
        if (connection != -1) {
            connections[count++] = connection;
        } else {
            break;
        }
    }

    printf("Acquired %d connections\n", count);

    for (int i = 0; i < count; i++) {
        FreeConnection(connections[i]);
    }

    return 0;
}