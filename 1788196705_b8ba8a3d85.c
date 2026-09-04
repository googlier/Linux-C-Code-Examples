#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int *connections;
    int count;
    int limit;
} ConnectionManager;

ConnectionManager* getInstance() {
    static ConnectionManager* instance = NULL;
    if (instance == NULL) {
        instance = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        instance->connections = (int*)malloc(MAX_CONNECTIONS * sizeof(int));
        instance->count = 0;
        instance->limit = MAX_CONNECTIONS;
    }
    return instance;
}

void connect(ConnectionManager* manager, int id) {
    if (manager->count < manager->limit) {
        manager->connections[manager->count++] = id;
        printf("Connected: %d\n", id);
    } else {
        printf("Connection limit reached\n");
    }
}

void disconnect(ConnectionManager* manager, int id) {
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == id) {
            manager->connections[i] = manager->connections[--manager->count];
            printf("Disconnected: %d\n", id);
            return;
        }
    }
    printf("Connection not found\n");
}

int main() {
    srand(time(NULL));
    ConnectionManager* manager = getInstance();

    for (int i = 0; i < 15; i++) {
        connect(manager, rand() % 100);
        disconnect(manager, rand() % 100);
    }

    free(manager->connections);
    free(manager);

    return 0;
}