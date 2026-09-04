#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connection_count;
} ConnectionManager;

ConnectionManager* ConnectionManager_instance = NULL;

ConnectionManager* get_connection_manager() {
    if (ConnectionManager_instance == NULL) {
        ConnectionManager_instance = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        ConnectionManager_instance->connection_count = 0;
    }
    return ConnectionManager_instance;
}

void connect() {
    ConnectionManager* manager = get_connection_manager();
    if (manager->connection_count < MAX_CONNECTIONS) {
        manager->connection_count++;
        printf("Connection established. Total connections: %d\n", manager->connection_count);
    } else {
        printf("Maximum connections reached.\n");
    }
}

void disconnect() {
    ConnectionManager* manager = get_connection_manager();
    if (manager->connection_count > 0) {
        manager->connection_count--;
        printf("Connection closed. Total connections: %d\n", manager->connection_count);
    } else {
        printf("No connections to close.\n");
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        if (rand() % 2 == 0) {
            connect();
        } else {
            disconnect();
        }
    }

    return 0;
}