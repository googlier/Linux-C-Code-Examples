#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int id;
} Connection;

static Connection *connections[MAX_CONNECTIONS];
static int connection_count = 0;
static int next_id = 0;

Connection* get_connection() {
    if (connection_count >= MAX_CONNECTIONS) {
        return NULL; // No more connections available
    }
    Connection* conn = (Connection*)malloc(sizeof(Connection));
    conn->id = next_id++;
    connections[connection_count++] = conn;
    return conn;
}

void release_connection(Connection* conn) {
    if (conn == NULL) {
        return;
    }
    for (int i = 0; i < connection_count; i++) {
        if (connections[i] == conn) {
            connections[i] = connections[connection_count - 1];
            connection_count--;
            free(conn);
            return;
        }
    }
}

// Problem: Implement a simple connection pool using Singleton and Factory Design Patterns

int main() {
    srand(time(NULL)); // Seed for random number generation

    for (int i = 0; i < 10; i++) {
        Connection* conn = get_connection();
        if (conn != NULL) {
            printf("Got connection with id %d\n", conn->id);
            // Simulate some work with the connection
            sleep(rand() % 3 + 1);
            release_connection(conn);
        } else {
            printf("No connections available\n");
        }
    }

    return 0;
}