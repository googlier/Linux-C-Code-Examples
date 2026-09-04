#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 10

typedef struct Connection {
    int id;
    struct Connection *next;
} Connection;

Connection *connections[MAX_CONNECTIONS] = {NULL};
int connection_count = 0;

Connection* getConnection() {
    if (connection_count == MAX_CONNECTIONS) {
        printf("No available connections\n");
        return NULL;
    }
    int id = rand() % 1000;
    Connection *conn = (Connection *)malloc(sizeof(Connection));
    conn->id = id;
    conn->next = connections[id % MAX_CONNECTIONS];
    connections[id % MAX_CONNECTIONS] = conn;
    connection_count++;
    return conn;
}

void releaseConnection(Connection *conn) {
    int id = conn->id;
    Connection **prev = &connections[id % MAX_CONNECTIONS];
    while (*prev != NULL) {
        if (*prev == conn) {
            *prev = conn->next;
            free(conn);
            connection_count--;
            return;
        }
        prev = &((*prev)->next);
    }
}

int main() {
    srand(time(NULL));
    Connection *conn1 = getConnection();
    Connection *conn2 = getConnection();
    if (conn1 != NULL) {
        printf("Connection 1 ID: %d\n", conn1->id);
        releaseConnection(conn1);
    }
    if (conn2 != NULL) {
        printf("Connection 2 ID: %d\n", conn2->id);
        releaseConnection(conn2);
    }
    return 0;
}