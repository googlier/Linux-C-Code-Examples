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

void connect(int id) {
    ConnectionManager* manager = getInstance();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = id;
        printf("Connected: %d\n", id);
    } else {
        printf("Connection limit reached\n");
    }
}

void disconnect(int id) {
    ConnectionManager* manager = getInstance();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == id) {
            manager->connections[i] = manager->connections[--manager->count];
            printf("Disconnected: %d\n", id);
            return;
        }
    }
    printf("ID not found\n");
}

int main() {
    srand(time(NULL));
    int ids[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int n = sizeof(ids) / sizeof(ids[0]);

    for (int i = 0; i < n; i++) {
        connect(ids[i]);
    }

    for (int i = 0; i < n; i++) {
        disconnect(ids[i]);
    }

    return 0;
}