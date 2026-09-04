#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* ConnectionManagerInstance() {
    static ConnectionManager instance;
    if (instance.count == 0) {
        instance.count = 0;
    }
    return &instance;
}

void Connect(ConnectionManager* manager, int id) {
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = id;
        printf("Connection %d established\n", id);
    } else {
        printf("Maximum connections reached\n");
    }
}

void Disconnect(ConnectionManager* manager, int id) {
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == id) {
            manager->connections[i] = manager->connections[--manager->count];
            printf("Connection %d disconnected\n", id);
            return;
        }
    }
    printf("Connection %d not found\n", id);
}

int main() {
    srand(time(0));

    ConnectionManager* manager = ConnectionManagerInstance();

    for (int i = 0; i < 10; i++) {
        Connect(manager, rand() % 100);
    }

    for (int i = 0; i < 5; i++) {
        Disconnect(manager, rand() % 100);
    }

    return 0;
}