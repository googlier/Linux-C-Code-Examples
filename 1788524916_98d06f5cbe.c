#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int *connections;
    int count;
    int max_count;
} ConnectionManager;

ConnectionManager *getInstance() {
    static ConnectionManager instance = { NULL, 0, MAX_CONNECTIONS };
    if (!instance.connections) {
        instance.connections = (int *)malloc(sizeof(int) * instance.max_count);
    }
    return &instance;
}

void connect(ConnectionManager *manager, int connection) {
    if (manager->count < manager->max_count) {
        manager->connections[manager->count++] = connection;
        printf("Connection %d established\n", connection);
    } else {
        printf("Max connections reached\n");
    }
}

void disconnect(ConnectionManager *manager, int connection) {
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == connection) {
            printf("Connection %d disconnected\n", connection);
            for (int j = i; j < manager->count - 1; j++) {
                manager->connections[j] = manager->connections[j + 1];
            }
            manager->count--;
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    ConnectionManager *manager = getInstance();

    int connection1 = rand() % 100;
    connect(manager, connection1);

    int connection2 = rand() % 100;
    connect(manager, connection2);

    disconnect(manager, connection1);

    int connection3 = rand() % 100;
    connect(manager, connection3);

    return 0;
}