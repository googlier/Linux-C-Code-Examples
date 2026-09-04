#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connection_id;
} Connection;

typedef struct {
    Connection* connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* manager = NULL;

Connection* ConnectionManager_getConnection() {
    if (manager == NULL) {
        manager = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        manager->count = 0;
    }
    if (manager->count >= MAX_CONNECTIONS) {
        printf("Max connections reached\n");
        return NULL;
    }
    Connection* new_connection = (Connection*)malloc(sizeof(Connection));
    new_connection->connection_id = rand() % 1000;
    manager->connections[manager->count++] = new_connection;
    return new_connection;
}

void ConnectionManager_releaseConnection(Connection* connection) {
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == connection) {
            free(manager->connections[i]);
            for (int j = i; j < manager->count - 1; j++) {
                manager->connections[j] = manager->connections[j + 1];
            }
            manager->count--;
            return;
        }
    }
}

int main() {
    srand(time(NULL));

    Connection* conn1 = ConnectionManager_getConnection();
    printf("Connection ID: %d\n", conn1->connection_id);

    Connection* conn2 = ConnectionManager_getConnection();
    printf("Connection ID: %d\n", conn2->connection_id);

    ConnectionManager_releaseConnection(conn1);

    Connection* conn3 = ConnectionManager_getConnection();
    printf("Connection ID: %d\n", conn3->connection_id);

    return 0;
}