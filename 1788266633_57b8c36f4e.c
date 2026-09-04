#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int id;
} Connection;

Connection* getConnection() {
    static Connection* connections[MAX_CONNECTIONS] = {0};
    static int count = 0;

    if (count >= MAX_CONNECTIONS) {
        printf("Connection limit reached\n");
        return NULL;
    }

    Connection* conn = (Connection*)malloc(sizeof(Connection));
    conn->id = count++;
    connections[count - 1] = conn;
    printf("Connection created with id: %d\n", conn->id);
    return conn;
}

void releaseConnection(Connection* conn) {
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (connections[i] == conn) {
            connections[i] = NULL;
            printf("Connection released with id: %d\n", conn->id);
            free(conn);
            return;
        }
    }
    printf("Invalid connection\n");
}

int main() {
    srand(time(NULL));

    Connection* conn1 = getConnection();
    Connection* conn2 = getConnection();
    Connection* conn3 = getConnection();

    releaseConnection(conn1);
    releaseConnection(conn2);

    Connection* conn4 = getConnection();

    releaseConnection(conn3);
    releaseConnection(conn4);

    return 0;
}