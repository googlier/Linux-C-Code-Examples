#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
    int (*connect)(int);
    void (*disconnect)(int);
} ConnectionManager;

ConnectionManager* getConnectionManager() {
    static ConnectionManager instance = {0};
    static int initialized = 0;

    if (!initialized) {
        instance.count = 0;
        instance.connect = (int (*)(int))malloc(sizeof(int (*)(int)));
        *instance.connect = connect;
        instance.disconnect = (void (*)(int))malloc(sizeof(void (*)(int)));
        *instance.disconnect = disconnect;
        initialized = 1;
    }

    return &instance;
}

int connect(int id) {
    ConnectionManager* manager = getConnectionManager();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = id;
        return 0;
    }
    return -1;
}

void disconnect(int id) {
    ConnectionManager* manager = getConnectionManager();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == id) {
            manager->connections[i] = manager->connections[--manager->count];
            break;
        }
    }
}

int main() {
    srand(time(0));
    int ids[10];
    for (int i = 0; i < 10; i++) {
        ids[i] = rand() % 100;
        if (connect(ids[i]) == -1) {
            printf("Failed to connect %d\n", ids[i]);
        }
    }

    for (int i = 0; i < 10; i++) {
        disconnect(ids[i]);
    }

    return 0;
}