#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connection_count;
} ConnectionManager;

ConnectionManager* connection_manager_instance = NULL;

ConnectionManager* get_connection_manager() {
    if (connection_manager_instance == NULL) {
        connection_manager_instance = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        connection_manager_instance->connection_count = 0;
    }
    return connection_manager_instance;
}

void connect() {
    ConnectionManager* manager = get_connection_manager();
    if (manager->connection_count < MAX_CONNECTIONS) {
        manager->connection_count++;
        printf("Connection successful. Total connections: %d\n", manager->connection_count);
    } else {
        printf("Connection failed. Maximum connections reached.\n");
    }
}

void disconnect() {
    ConnectionManager* manager = get_connection_manager();
    if (manager->connection_count > 0) {
        manager->connection_count--;
        printf("Connection closed. Total connections: %d\n", manager->connection_count);
    } else {
        printf("No active connections to close.\n");
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 15; i++) {
        int action = rand() % 2;
        if (action == 0) {
            connect();
        } else {
            disconnect();
        }
    }

    return 0;
}