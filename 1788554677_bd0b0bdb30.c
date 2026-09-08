#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 100
typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* getInstance() {
    static ConnectionManager instance;
    instance.count = 0;
    return &instance;
}

int allocateConnection() {
    ConnectionManager* manager = getInstance();
    if (manager->count >= MAX_CONNECTIONS) {
        printf("No available connections\n");
        return -1;
    }
    manager->connections[manager->count] = manager->count + 1;
    return manager->connections[manager->count++];
}

void freeConnection(int connection) {
    ConnectionManager* manager = getInstance();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == connection) {
            manager->connections[i] = manager->connections[--manager->count];
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 150; i++) {
        int connection = allocateConnection();
        if (connection != -1) {
            printf("Connection %d allocated\n", connection);
        }
        if (i % 10 == 0) {
            int toFree = rand() % (MAX_CONNECTIONS / 2);
            freeConnection(toFree);
            printf("Connection %d freed\n", toFree);
        }
    }
    return 0;
}