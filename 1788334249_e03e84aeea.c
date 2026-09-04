#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10
typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* get_connection_manager() {
    static ConnectionManager manager = {0};
    return &manager;
}

void connect(ConnectionManager* manager, int connection) {
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = connection;
        printf("Connection %d established\n", connection);
    } else {
        printf("Maximum connections reached\n");
    }
}

void disconnect(ConnectionManager* manager, int connection) {
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == connection) {
            for (int j = i; j < manager->count - 1; j++) {
                manager->connections[j] = manager->connections[j + 1];
            }
            manager->count--;
            printf("Connection %d disconnected\n", connection);
            return;
        }
    }
    printf("Connection %d not found\n", connection);
}

int main() {
    srand(time(NULL));
    ConnectionManager* manager = get_connection_manager();

    for (int i = 0; i < 15; i++) {
        connect(manager, rand() % 100);
    }

    for (int i = 0; i < 10; i++) {
        disconnect(manager, rand() % 100);
    }

    return 0;
}