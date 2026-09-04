#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 5
typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
    int nextConnection;
} ConnectionManager;

ConnectionManager* getInstance() {
    static ConnectionManager instance;
    static int initialized = 0;

    if (!initialized) {
        instance.count = 0;
        instance.nextConnection = 0;
        initialized = 1;
    }

    return &instance;
}

int getConnection() {
    ConnectionManager* manager = getInstance();
    if (manager->count >= MAX_CONNECTIONS) {
        printf("No more connections available\n");
        return -1;
    }
    int connection = manager->nextConnection;
    manager->connections[manager->count++] = connection;
    manager->nextConnection = (manager->nextConnection + 1) % MAX_CONNECTIONS;
    return connection;
}

void releaseConnection(int connection) {
    ConnectionManager* manager = getInstance();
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
    srand(time(0));
    int connections[MAX_CONNECTIONS];
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        connections[i] = getConnection();
    }
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        releaseConnection(connections[i]);
    }
    return 0;
}