#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int id;
    char* data;
} Connection;

typedef struct {
    Connection connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* ConnectionManager_getInstance() {
    static ConnectionManager instance;
    if (instance.count == 0) {
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            instance.connections[i].id = i;
            instance.connections[i].data = NULL;
        }
    }
    return &instance;
}

Connection* ConnectionManager_getConnection(int id) {
    ConnectionManager* manager = ConnectionManager_getInstance();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i].id == id) {
            return &manager->connections[i];
        }
    }
    return NULL;
}

void ConnectionManager_addConnection(Connection* connection) {
    ConnectionManager* manager = ConnectionManager_getInstance();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = *connection;
    }
}

// Problem: Generate a random connection ID and print its data
int main() {
    srand(time(NULL));
    int id = rand() % MAX_CONNECTIONS;
    Connection* connection = ConnectionManager_getConnection(id);
    if (connection != NULL) {
        printf("Connection ID: %d, Data: %s\n", connection->id, connection->data);
    } else {
        printf("Connection ID %d not found\n", id);
    }
    return 0;
}