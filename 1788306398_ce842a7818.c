#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int id;
    int active;
} Connection;

typedef struct {
    Connection connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* getConnectionManager() {
    static ConnectionManager* instance = NULL;
    if (instance == NULL) {
        instance = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        instance->count = 0;
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            instance->connections[i].id = i;
            instance->connections[i].active = 0;
        }
    }
    return instance;
}

int getConnection() {
    ConnectionManager* manager = getConnectionManager();
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (!manager->connections[i].active) {
            manager->connections[i].active = 1;
            return manager->connections[i].id;
        }
    }
    return -1;
}

void releaseConnection(int id) {
    ConnectionManager* manager = getConnectionManager();
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (manager->connections[i].id == id) {
            manager->connections[i].active = 0;
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 20; i++) {
        int id = getConnection();
        if (id != -1) {
            printf("Connection %d acquired\n", id);
            releaseConnection(id);
            printf("Connection %d released\n", id);
        } else {
            printf("No available connections\n");
        }
    }

    return 0;
}