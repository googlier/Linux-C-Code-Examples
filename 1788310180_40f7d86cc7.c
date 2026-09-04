#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connection_id;
} Connection;

Connection* ConnectionPool[MAX_CONNECTIONS];
int pool_size = 0;

Connection* getConnection() {
    if (pool_size == 0) {
        return NULL;
    }
    Connection* connection = ConnectionPool[--pool_size];
    return connection;
}

void releaseConnection(Connection* connection) {
    if (pool_size < MAX_CONNECTIONS) {
        ConnectionPool[pool_size++] = connection;
    }
}

// Problem: Implement a simple connection pool using the Singleton design pattern.
// The pool should allow up to 5 connections. Implement functions to get and release a connection.

int main() {
    srand(time(0));

    // Initialize connection pool
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        Connection* connection = (Connection*)malloc(sizeof(Connection));
        connection->connection_id = i;
        ConnectionPool[i] = connection;
    }

    // Simulate getting and releasing connections
    for (int i = 0; i < 10; i++) {
        Connection* connection = getConnection();
        if (connection) {
            printf("Got connection %d\n", connection->connection_id);
            releaseConnection(connection);
        } else {
            printf("No connections available\n");
        }
    }

    // Free allocated memory
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        free(ConnectionPool[i]);
    }

    return 0;
}