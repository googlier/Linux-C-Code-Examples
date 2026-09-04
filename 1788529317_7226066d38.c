#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
        memset(&instance, 0, sizeof(ConnectionManager));
        initialized = 1;
    }
    return &instance;
}

int allocateConnection(int id) {
    ConnectionManager* manager = getInstance();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = id;
        return 1;
    }
    return 0;
}

void releaseConnection(int id) {
    ConnectionManager* manager = getInstance();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == id) {
            manager->connections[i] = manager->connections[--manager->count];
            break;
        }
    }
}

// Problem: Implement a simple server that can handle up to 5 concurrent connections
// Each client sends a request with a unique ID. The server should allocate a connection
// if available and respond with "Connection allocated" or "No connection available".
// If the client disconnects, the server should release the connection.

int main() {
    int id;
    char request[100];
    while (1) {
        printf("Enter client ID: ");
        fgets(request, 100, stdin);
        id = atoi(request);
        if (allocateConnection(id)) {
            printf("Connection allocated\n");
        } else {
            printf("No connection available\n");
        }
        printf("Enter 'q' to quit or any other key to continue: ");
        fgets(request, 100, stdin);
        if (request[0] == 'q') {
            break;
        }
        releaseConnection(id);
    }
    return 0;
}