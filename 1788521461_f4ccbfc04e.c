#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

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

int addConnection(int id) {
    ConnectionManager* manager = getInstance();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = id;
        return 0;
    }
    return -1;
}

int main() {
    srand(time(0));
    int id;
    for (int i = 0; i < 15; i++) {
        id = rand() % 100;
        if (addConnection(id) == 0) {
            printf("Connection %d added\n", id);
        } else {
            printf("Failed to add connection %d\n", id);
        }
    }
    return 0;
}