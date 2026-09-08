#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int id;
    int used;
} Connection;

Connection connections[MAX_CONNECTIONS];

void init_connections() {
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        connections[i].id = i;
        connections[i].used = 0;
    }
}

Connection* get_connection() {
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (!connections[i].used) {
            connections[i].used = 1;
            return &connections[i];
        }
    }
    return NULL;
}

void release_connection(Connection* conn) {
    if (conn) {
        conn->used = 0;
    }
}

// Problem: Implement a simple connection pool using the Singleton Design Pattern
int main() {
    srand(time(NULL));
    init_connections();

    Connection* conn = get_connection();
    if (conn) {
        printf("Connection ID: %d\n", conn->id);
        release_connection(conn);
    } else {
        printf("No available connections\n");
    }

    return 0;
}