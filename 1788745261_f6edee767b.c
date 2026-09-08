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
    static ConnectionManager instance;
    static int initialized = 0;

    if (!initialized) {
        instance.count = 0;
        initialized = 1;
    }

    return &instance;
}

void connect(ConnectionManager* manager, int id) {
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = id;
        printf("Connected %d\n", id);
    } else {
        printf("Connection limit reached\n");
    }
}

void disconnect(ConnectionManager* manager, int id) {
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == id) {
            for (int j = i; j < manager->count - 1; j++) {
                manager->connections[j] = manager->connections[j + 1];
            }
            manager->count--;
            printf("Disconnected %d\n", id);
            return;
        }
    }
    printf("Connection not found\n");
}

int main() {
    srand(time(NULL));

    ConnectionManager* manager = getConnectionManager();

    for (int i = 0; i < 15; i++) {
        connect(manager, rand() % 100);
    }

    for (int i = 0; i < 15; i++) {
        disconnect(manager, rand() % 100);
    }

    return 0;
}