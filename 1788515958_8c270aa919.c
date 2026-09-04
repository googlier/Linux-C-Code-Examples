#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
    int lock;
} ConnectionManager;

ConnectionManager *get_connection_manager() {
    static ConnectionManager *instance = NULL;
    if (instance == NULL) {
        instance = (ConnectionManager *)malloc(sizeof(ConnectionManager));
        instance->count = 0;
        instance->lock = 0;
    }
    return instance;
}

int get_connection() {
    ConnectionManager *manager = get_connection_manager();
    if (manager->lock || manager->count >= MAX_CONNECTIONS) {
        return -1;
    }
    manager->connections[manager->count++] = rand() % 100;
    return manager->count - 1;
}

void release_connection(int id) {
    ConnectionManager *manager = get_connection_manager();
    if (id < 0 || id >= manager->count || manager->lock) {
        return;
    }
    manager->lock = 1;
    for (int i = id; i < manager->count - 1; i++) {
        manager->connections[i] = manager->connections[i + 1];
    }
    manager->count--;
    manager->lock = 0;
}

int main() {
    srand(time(0));

    for (int i = 0; i < 10; i++) {
        int id = get_connection();
        if (id != -1) {
            printf("Connection %d acquired\n", id);
        } else {
            printf("No more connections available\n");
        }
    }

    for (int i = 0; i < 5; i++) {
        release_connection(i);
        printf("Connection %d released\n", i);
    }

    return 0;
}