#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5
typedef struct {
    int id;
    int is_connected;
} Connection;

Connection connections[MAX_CONNECTIONS];

Connection* get_connection() {
    static int next_id = 0;
    if (next_id >= MAX_CONNECTIONS) return NULL;
    Connection* conn = &connections[next_id++];
    conn->is_connected = 1;
    return conn;
}

void release_connection(Connection* conn) {
    if (conn && conn->is_connected) {
        conn->is_connected = 0;
    }
}

// Problem: Implement a simple connection pool using the Singleton design pattern

int main() {
    srand(time(NULL));

    Connection* conn1 = get_connection();
    if (conn1) {
        printf("Connection 1 ID: %d\n", conn1->id);
        release_connection(conn1);
    } else {
        printf("No available connections\n");
    }

    Connection* conn2 = get_connection();
    if (conn2) {
        printf("Connection 2 ID: %d\n", conn2->id);
        release_connection(conn2);
    } else {
        printf("No available connections\n");
    }

    // Simulate more requests
    Connection* conn3 = get_connection();
    if (conn3) {
        printf("Connection 3 ID: %d\n", conn3->id);
        release_connection(conn3);
    } else {
        printf("No available connections\n");
    }

    Connection* conn4 = get_connection();
    if (conn4) {
        printf("Connection 4 ID: %d\n", conn4->id);
        release_connection(conn4);
    } else {
        printf("No available connections\n");
    }

    Connection* conn5 = get_connection();
    if (conn5) {
        printf("Connection 5 ID: %d\n", conn5->id);
        release_connection(conn5);
    } else {
        printf("No available connections\n");
    }

    Connection* conn6 = get_connection();
    if (conn6) {
        printf("Connection 6 ID: %d\n", conn6->id);
        release_connection(conn6);
    } else {
        printf("No available connections\n");
    }

    return 0;
}