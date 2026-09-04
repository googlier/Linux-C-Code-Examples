#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connection_count;
    int connections[MAX_CONNECTIONS];
} ConnectionManager;

ConnectionManager* connection_manager_instance = NULL;

ConnectionManager* get_connection_manager() {
    if (connection_manager_instance == NULL) {
        connection_manager_instance = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        connection_manager_instance->connection_count = 0;
        srand(time(NULL));
    }
    return connection_manager_instance;
}

int get_connection() {
    ConnectionManager* manager = get_connection_manager();
    if (manager->connection_count >= MAX_CONNECTIONS) {
        printf("No more connections available\n");
        return -1;
    }
    manager->connections[manager->connection_count++] = rand() % 100;
    return manager->connections[manager->connection_count - 1];
}

void release_connection(int connection_id) {
    ConnectionManager* manager = get_connection_manager();
    int i;
    for (i = 0; i < manager->connection_count; i++) {
        if (manager->connections[i] == connection_id) {
            manager->connections[i] = manager->connections[--manager->connection_count];
            return;
        }
    }
    printf("Connection not found\n");
}

int main() {
    int conn1 = get_connection();
    int conn2 = get_connection();
    printf("Connection IDs: %d, %d\n", conn1, conn2);
    release_connection(conn1);
    printf("Released connection ID: %d\n", conn1);
    return 0;
}