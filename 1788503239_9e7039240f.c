#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} DatabaseConnectionManager;

DatabaseConnectionManager* dbManager = NULL;

DatabaseConnectionManager* getDatabaseConnectionManager() {
    if (dbManager == NULL) {
        dbManager = (DatabaseConnectionManager*)malloc(sizeof(DatabaseConnectionManager));
        dbManager->count = 0;
    }
    return dbManager;
}

int getConnection() {
    DatabaseConnectionManager* manager = getDatabaseConnectionManager();
    if (manager->count < MAX_CONNECTIONS) {
        int connection = rand() % 100; // Simulate database connection
        manager->connections[manager->count++] = connection;
        return connection;
    } else {
        printf("Connection limit reached\n");
        return -1;
    }
}

void releaseConnection(int connection) {
    DatabaseConnectionManager* manager = getDatabaseConnectionManager();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == connection) {
            manager->connections[i] = manager->connections[manager->count - 1];
            manager->count--;
            return;
        }
    }
    printf("Connection not found\n");
}

int main() {
    srand(time(NULL));

    int connections[5];

    for (int i = 0; i < 5; i++) {
        connections[i] = getConnection();
        if (connections[i] != -1) {
            printf("Got connection: %d\n", connections[i]);
        }
    }

    for (int i = 0; i < 5; i++) {
        releaseConnection(connections[i]);
        printf("Released connection: %d\n", connections[i]);
    }

    return 0;
}