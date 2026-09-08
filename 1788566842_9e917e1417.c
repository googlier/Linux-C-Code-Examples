#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* getConnectionPool() {
    static ConnectionPool pool;
    static int initialized = 0;
    if (!initialized) {
        pool.count = 0;
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            pool.connections[i] = -1; // -1 indicates unused connection
        }
        initialized = 1;
    }
    return &pool;
}

int getAvailableConnection() {
    ConnectionPool* pool = getConnectionPool();
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (pool->connections[i] == -1) {
            pool->connections[i] = i; // Simulate connection
            return i;
        }
    }
    return -1; // No available connections
}

void releaseConnection(int connectionId) {
    ConnectionPool* pool = getConnectionPool();
    if (connectionId >= 0 && connectionId < MAX_CONNECTIONS && pool->connections[connectionId] != -1) {
        pool->connections[connectionId] = -1; // Release connection
    }
}

int main() {
    srand(time(NULL));
    int numConnections = rand() % (MAX_CONNECTIONS + 1);
    for (int i = 0; i < numConnections; i++) {
        int connId = getAvailableConnection();
        if (connId != -1) {
            printf("Connection %d obtained\n", connId);
        } else {
            printf("No available connections\n");
        }
    }
    for (int i = 0; i < numConnections; i++) {
        releaseConnection(rand() % MAX_CONNECTIONS);
    }
    return 0;
}