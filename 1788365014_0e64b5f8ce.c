#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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
        instance.count = 0;
        initialized = 1;
    }

    return &instance;
}

void connect(int id) {
    ConnectionManager* manager = getInstance();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = id;
        printf("Connection %d established\n", id);
    } else {
        printf("Maximum connections reached\n");
    }
}

void disconnect(int id) {
    ConnectionManager* manager = getInstance();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == id) {
            for (int j = i; j < manager->count - 1; j++) {
                manager->connections[j] = manager->connections[j + 1];
            }
            manager->count--;
            printf("Connection %d disconnected\n", id);
            return;
        }
    }
    printf("Connection %d not found\n", id);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        connect(rand() % 100);
        disconnect(rand() % 100);
    }

    return 0;
}