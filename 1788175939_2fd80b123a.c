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
    static ConnectionPool* pool = NULL;
    if (pool == NULL) {
        pool = (ConnectionPool*)malloc(sizeof(ConnectionPool));
        pool->count = 0;
    }
    return pool;
}

int getConnection() {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count < MAX_CONNECTIONS) {
        int id = rand() % 100;
        pool->connections[pool->count++] = id;
        return id;
    }
    return -1;
}

void releaseConnection(int id) {
    ConnectionPool* pool = getConnectionPool();
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == id) {
            pool->connections[i] = pool->connections[pool->count - 1];
            pool->count--;
            return;
        }
    }
}

// Problem: Implement a simple TCP client that connects to a server and sends a random message.

int main() {
    srand(time(0));
    int id = getConnection();
    if (id == -1) {
        printf("No available connections\n");
        return 1;
    }

    // Simulate sending a random message
    char message[100];
    snprintf(message, sizeof(message), "Message %d", id);
    printf("Sending message: %s\n", message);

    // Simulate releasing the connection
    releaseConnection(id);
    printf("Connection released\n");

    return 0;
}