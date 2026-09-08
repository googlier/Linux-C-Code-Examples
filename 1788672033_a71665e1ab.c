#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct Connection {
    int id;
    int status;
} Connection;

typedef struct ConnectionManager {
    Connection connections[MAX_CONNECTIONS];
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

int connect(int id) {
    ConnectionManager* manager = getInstance();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count].id = id;
        manager->connections[manager->count].status = 1;
        manager->count++;
        return 1;
    }
    return 0;
}

int disconnect(int id) {
    ConnectionManager* manager = getInstance();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i].id == id) {
            manager->connections[i].status = 0;
            return 1;
        }
    }
    return 0;
}

int isConnected(int id) {
    ConnectionManager* manager = getInstance();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i].id == id && manager->connections[i].status == 1) {
            return 1;
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));

    int id = rand() % 100;
    int status = connect(id);

    if (status) {
        printf("Connection %d established\n", id);
        if (isConnected(id)) {
            printf("Connection %d is active\n", id);
            disconnect(id);
            printf("Connection %d disconnected\n", id);
        }
    } else {
        printf("Failed to establish connection\n");
    }

    return 0;
}