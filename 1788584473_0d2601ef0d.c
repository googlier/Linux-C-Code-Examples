#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* getInstance() {
    static ConnectionManager instance;
    static int initialized = 0;

    if (!initialized) {
        instance.count = 0;
        initialized = 1;
    }

    return &instance;
}

int getConnection() {
    ConnectionManager* manager = getInstance();

    if (manager->count >= MAX_CONNECTIONS) {
        return -1; // No available connections
    }

    return manager->connections[manager->count++] = rand() % 10000; // Simulate connection ID
}

void releaseConnection(int connectionID) {
    ConnectionManager* manager = getInstance();

    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == connectionID) {
            manager->connections[i] = manager->connections[--manager->count];
            return;
        }
    }
}

int main() {
    srand(time(NULL));

    printf("Requesting connection...\n");
    int connectionID = getConnection();
    if (connectionID == -1) {
        printf("No available connections\n");
    } else {
        printf("Connection ID: %d\n", connectionID);

        // Simulate using the connection for 5 seconds
        sleep(5);

        printf("Releasing connection...\n");
        releaseConnection(connectionID);
    }

    return 0;
}