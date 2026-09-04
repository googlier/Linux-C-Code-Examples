#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5
typedef struct Connection {
    int id;
    struct Connection *next;
} Connection;

typedef struct ConnectionPool {
    Connection *connections;
    int count;
} ConnectionPool;

ConnectionPool* connectionPool;

Connection* getConnection() {
    if (connectionPool->count == 0) {
        printf("No available connections\n");
        return NULL;
    }
    Connection* conn = connectionPool->connections;
    connectionPool->connections = connectionPool->connections->next;
    connectionPool->count--;
    return conn;
}

void releaseConnection(Connection* conn) {
    conn->next = connectionPool->connections;
    connectionPool->connections = conn;
    connectionPool->count++;
    if (connectionPool->count > MAX_CONNECTIONS) {
        printf("Exceeded maximum connections\n");
        exit(1);
    }
}

void initConnectionPool() {
    connectionPool = (ConnectionPool*)malloc(sizeof(ConnectionPool));
    connectionPool->connections = NULL;
    connectionPool->count = 0;
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        Connection* conn = (Connection*)malloc(sizeof(Connection));
        conn->id = i;
        conn->next = connectionPool->connections;
        connectionPool->connections = conn;
        connectionPool->count++;
    }
}

void closeConnectionPool() {
    Connection* conn = connectionPool->connections;
    while (conn != NULL) {
        Connection* next = conn->next;
        free(conn);
        conn = next;
    }
    free(connectionPool);
}

int main() {
    srand(time(0));
    initConnectionPool();
    for (int i = 0; i < 10; i++) {
        Connection* conn = getConnection();
        if (conn != NULL) {
            printf("Using connection %d\n", conn->id);
            releaseConnection(conn);
        }
    }
    closeConnectionPool();
    return 0;
}