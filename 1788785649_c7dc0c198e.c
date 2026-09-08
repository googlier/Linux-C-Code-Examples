#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int id;
    int in_use;
} Connection;

typedef struct {
    Connection connections[MAX_CONNECTIONS];
    int next_id;
} ConnectionManager;

ConnectionManager* getInstance() {
    static ConnectionManager* instance = NULL;
    if (instance == NULL) {
        instance = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            instance->connections[i].id = i;
            instance->connections[i].in_use = 0;
        }
        instance->next_id = 0;
    }
    return instance;
}

int getConnection() {
    ConnectionManager* manager = getInstance();
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (!manager->connections[i].in_use) {
            manager->connections[i].in_use = 1;
            return manager->connections[i].id;
        }
    }
    return -1;
}

void releaseConnection(int id) {
    ConnectionManager* manager = getInstance();
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (manager->connections[i].id == id) {
            manager->connections[i].in_use = 0;
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    int connections[10];

    for (int i = 0; i < 10; i++) {
        connections[i] = getConnection();
        printf("Connection %d acquired\n", connections[i]);
    }

    for (int i = 0; i < 10; i++) {
        releaseConnection(connections[i]);
        printf("Connection %d released\n", connections[i]);
    }

    return 0;
}