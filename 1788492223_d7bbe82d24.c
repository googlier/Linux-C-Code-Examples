#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct Connection {
    int id;
    int inUse;
} Connection;

typedef struct ConnectionManager {
    Connection connections[MAX_CONNECTIONS];
    int nextId;
} ConnectionManager;

ConnectionManager* get_connection_manager() {
    static ConnectionManager *instance = NULL;
    if (instance == NULL) {
        instance = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            instance->connections[i].id = i;
            instance->connections[i].inUse = 0;
        }
        instance->nextId = 0;
    }
    return instance;
}

int get_connection() {
    ConnectionManager *manager = get_connection_manager();
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (!manager->connections[i].inUse) {
            manager->connections[i].inUse = 1;
            return manager->connections[i].id;
        }
    }
    return -1;
}

void release_connection(int id) {
    ConnectionManager *manager = get_connection_manager();
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (manager->connections[i].id == id) {
            manager->connections[i].inUse = 0;
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    int connections[10];
    for (int i = 0; i < 10; i++) {
        connections[i] = get_connection();
    }
    for (int i = 0; i < 10; i++) {
        release_connection(connections[i]);
    }
    return 0;
}