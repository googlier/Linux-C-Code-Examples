#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int id;
    int used;
} Connection;

Connection connections[MAX_CONNECTIONS];

void initConnections() {
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        connections[i].id = i;
        connections[i].used = 0;
    }
}

Connection* getConnection() {
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (!connections[i].used) {
            connections[i].used = 1;
            return &connections[i];
        }
    }
    return NULL;
}

void releaseConnection(Connection* conn) {
    if (conn != NULL) {
        conn->used = 0;
    }
}

// Problem: Implement a simple connection pool to manage database connections

int main() {
    srand(time(NULL));
    initConnections();

    Connection* conn1 = getConnection();
    if (conn1 != NULL) {
        printf("Connection 1 ID: %d\n", conn1->id);
        releaseConnection(conn1);
    } else {
        printf("No available connections\n");
    }

    Connection* conn2 = getConnection();
    if (conn2 != NULL) {
        printf("Connection 2 ID: %d\n", conn2->id);
        releaseConnection(conn2);
    } else {
        printf("No available connections\n");
    }

    Connection* conn3 = getConnection();
    if (conn3 != NULL) {
        printf("Connection 3 ID: %d\n", conn3->id);
        releaseConnection(conn3);
    } else {
        printf("No available connections\n");
    }

    return 0;
}