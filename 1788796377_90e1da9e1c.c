#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int id;
    int used;
} DatabaseConnection;

DatabaseConnection connections[MAX_CONNECTIONS];

DatabaseConnection* getDatabaseConnection() {
    static DatabaseConnection* instance = NULL;
    if (instance == NULL) {
        instance = (DatabaseConnection*)malloc(sizeof(DatabaseConnection) * MAX_CONNECTIONS);
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            instance[i].id = i;
            instance[i].used = 0;
        }
    }
    return instance;
}

int getNextAvailableConnection() {
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (connections[i].used == 0) {
            connections[i].used = 1;
            return connections[i].id;
        }
    }
    return -1;
}

void releaseConnection(int id) {
    connections[id].used = 0;
}

// Problem: Implement a function to simulate database operations using a Singleton pattern to manage connections

int main() {
    srand(time(NULL));

    int connId = getNextAvailableConnection();
    if (connId != -1) {
        printf("Connection %d acquired\n", connId);
        // Simulate some operations
        sleep(1);
        releaseConnection(connId);
        printf("Connection %d released\n", connId);
    } else {
        printf("No available connections\n");
    }

    return 0;
}