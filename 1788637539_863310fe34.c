#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* ConnectionManagerGetInstance() {
    static ConnectionManager instance;
    static int initialized = 0;

    if (!initialized) {
        instance.count = 0;
        initialized = 1;
    }

    return &instance;
}

int AddConnection(int id) {
    ConnectionManager* manager = ConnectionManagerGetInstance();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = id;
        return 1;
    }
    return 0;
}

void RemoveConnection(int id) {
    ConnectionManager* manager = ConnectionManagerGetInstance();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == id) {
            manager->connections[i] = manager->connections[--manager->count];
            break;
        }
    }
}

int IsConnectionActive(int id) {
    ConnectionManager* manager = ConnectionManagerGetInstance();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == id) {
            return 1;
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));
    int id = rand() % 100;

    AddConnection(id);
    if (IsConnectionActive(id)) {
        printf("Connection %d is active\n", id);
    }

    RemoveConnection(id);
    if (!IsConnectionActive(id)) {
        printf("Connection %d is no longer active\n", id);
    }

    return 0;
}