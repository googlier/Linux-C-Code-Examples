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
    if (instance.count == 0) {
        instance.count = 0;
    }
    return &instance;
}

void connect(int id) {
    ConnectionManager* manager = getInstance();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count] = id;
        manager->count++;
        printf("Connection %d established\n", id);
    } else {
        printf("Maximum connections reached\n");
    }
}

void disconnect(int id) {
    ConnectionManager* manager = getInstance();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == id) {
            manager->connections[i] = manager->connections[manager->count - 1];
            manager->count--;
            printf("Connection %d disconnected\n", id);
            return;
        }
    }
    printf("Connection %d not found\n", id);
}

int main() {
    srand(time(NULL));
    int id = rand() % 100;
    connect(id);
    disconnect(id);
    return 0;
}