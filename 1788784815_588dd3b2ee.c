#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int id;
    int status;
} Connection;

Connection* getConnection(int id) {
    static Connection* connections[MAX_CONNECTIONS] = { NULL };
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (connections[i] == NULL) {
            connections[i] = (Connection*)malloc(sizeof(Connection));
            connections[i]->id = id;
            connections[i]->status = 1;
            return connections[i];
        }
    }
    return NULL;
}

void freeConnection(Connection* conn) {
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (connections[i] == conn) {
            connections[i] = NULL;
            free(conn);
            return;
        }
    }
}

// Problem: Simulate a connection pool to manage multiple connections
// Assume there are 5 connections available in the pool
// Implement functions to get and free connections

int main() {
    srand(time(NULL));

    Connection* conn1 = getConnection(1);
    Connection* conn2 = getConnection(2);
    Connection* conn3 = getConnection(3);

    if (conn1 != NULL) {
        printf("Connection 1 acquired\n");
        freeConnection(conn1);
        printf("Connection 1 freed\n");
    }

    if (conn2 != NULL) {
        printf("Connection 2 acquired\n");
        freeConnection(conn2);
        printf("Connection 2 freed\n");
    }

    if (conn3 != NULL) {
        printf("Connection 3 acquired\n");
        freeConnection(conn3);
        printf("Connection 3 freed\n");
    }

    return 0;
}