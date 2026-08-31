#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 5
typedef struct Connection {
    int id;
    int status;
} Connection;

typedef struct ConnectionManager {
    Connection connections[MAX_CONNECTIONS];
    int nextId;
} ConnectionManager;

ConnectionManager* ConnectionManager_getInstance() {
    static ConnectionManager instance;
    static int initialized = 0;
    if (!initialized) {
        instance.nextId = 0;
        initialized = 1;
    }
    return &instance;
}

Connection* ConnectionManager_getConnection() {
    ConnectionManager* manager = ConnectionManager_getInstance();
    if (manager->nextId >= MAX_CONNECTIONS) {
        return NULL;
    }
    Connection* connection = &manager->connections[manager->nextId++];
    connection->id = manager->nextId - 1;
    connection->status = 1;
    return connection;
}

void ConnectionManager_releaseConnection(Connection* connection) {
    connection->status = 0;
}

// Problem: Implement a program that simulates a simple connection manager for a server. The server can handle up to 5 connections at a time. Implement a function to get a connection and a function to release a connection. Use the Singleton design pattern to ensure that only one instance of the connection manager is created.

int main() {
    srand(time(NULL));
    Connection* connection = ConnectionManager_getConnection();
    if (connection != NULL) {
        printf("Connection ID: %d\n", connection->id);
        ConnectionManager_releaseConnection(connection);
    } else {
        printf("No available connections\n");
    }
    return 0;
}