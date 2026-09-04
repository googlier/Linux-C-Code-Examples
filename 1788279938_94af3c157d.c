#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int id;
} Connection;

static Connection *connections[MAX_CONNECTIONS] = {NULL};

Connection* getConnection() {
    static int count = 0;
    if (count >= MAX_CONNECTIONS) {
        printf("No more connections available\n");
        return NULL;
    }
    Connection *conn = (Connection*)malloc(sizeof(Connection));
    conn->id = count++;
    connections[count - 1] = conn;
    return conn;
}

void releaseConnection(Connection *conn) {
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (connections[i] == conn) {
            connections[i] = NULL;
            free(conn);
            return;
        }
    }
    printf("Invalid connection\n");
}

// Problem: Implement a simple connection pool using Singleton Design Pattern

int main() {
    srand(time(NULL));

    Connection *conn1 = getConnection();
    Connection *conn2 = getConnection();
    Connection *conn3 = getConnection();
    Connection *conn4 = getConnection();
    Connection *conn5 = getConnection();
    Connection *conn6 = getConnection();

    releaseConnection(conn1);
    releaseConnection(conn3);
    releaseConnection(conn5);

    Connection *newConn1 = getConnection();
    Connection *newConn2 = getConnection();

    releaseConnection(newConn1);
    releaseConnection(newConn2);

    return 0;
}