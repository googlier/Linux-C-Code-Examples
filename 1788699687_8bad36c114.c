#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* getConnectionManager() {
    static ConnectionManager manager;
    if (manager.count == 0) {
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            manager.connections[i] = -1;
        }
        manager.count = 0;
    }
    return &manager;
}

int getAvailableConnection() {
    ConnectionManager* manager = getConnectionManager();
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (manager->connections[i] == -1) {
            manager->connections[i] = i;
            manager->count++;
            return i;
        }
    }
    return -1;
}

void releaseConnection(int id) {
    ConnectionManager* manager = getConnectionManager();
    if (id >= 0 && id < MAX_CONNECTIONS && manager->connections[id] == id) {
        manager->connections[id] = -1;
        manager->count--;
    }
}

// Problem: Simulate a connection pool using Singleton Design Pattern
int main() {
    srand(time(NULL));

    for (int i = 0; i < 15; i++) {
        int id = getAvailableConnection();
        if (id != -1) {
            printf("Connection %d acquired\n", id);
        } else {
            printf("No available connections\n");
        }
        sleep(1);
    }

    for (int i = 0; i < 5; i++) {
        int id = rand() % MAX_CONNECTIONS;
        releaseConnection(id);
        printf("Connection %d released\n", id);
        sleep(1);
    }

    return 0;
}