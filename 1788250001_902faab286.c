#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int id;
    int connected;
} Connection;

typedef struct {
    Connection connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager *get_connection_manager() {
    static ConnectionManager manager = {0};
    return &manager;
}

int connect(ConnectionManager *manager, int id) {
    if (manager->count >= MAX_CONNECTIONS) {
        printf("Max connections reached\n");
        return -1;
    }
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i].id == id && manager->connections[i].connected) {
            printf("Already connected\n");
            return -1;
        }
    }
    manager->connections[manager->count].id = id;
    manager->connections[manager->count].connected = 1;
    manager->count++;
    return 0;
}

void disconnect(ConnectionManager *manager, int id) {
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i].id == id) {
            manager->connections[i].connected = 0;
            return;
        }
    }
    printf("Connection not found\n");
}

// Problem: Implement a simple server that manages connections for 10 clients
int main() {
    srand(time(NULL));
    ConnectionManager *manager = get_connection_manager();

    for (int i = 0; i < SIZE; i++) {
        int id = rand() % 100;
        int result = connect(manager, id);
        if (result == 0) {
            printf("Client %d connected\n", id);
        } else {
            printf("Client %d connection failed\n", id);
        }
    }

    for (int i = 0; i < SIZE; i++) {
        int id = rand() % 100;
        disconnect(manager, id);
        printf("Client %d disconnected\n", id);
    }

    return 0;
}