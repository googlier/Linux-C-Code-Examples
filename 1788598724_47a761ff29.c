#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connection_id;
} Connection;

Connection *connections[MAX_CONNECTIONS];
int connection_count = 0;

Connection* get_connection(int connection_id) {
    for (int i = 0; i < connection_count; i++) {
        if (connections[i]->connection_id == connection_id) {
            return connections[i];
        }
    }
    if (connection_count < MAX_CONNECTIONS) {
        Connection *new_connection = (Connection *)malloc(sizeof(Connection));
        new_connection->connection_id = connection_id;
        connections[connection_count++] = new_connection;
        return new_connection;
    }
    return NULL;
}

void release_connection(int connection_id) {
    for (int i = 0; i < connection_count; i++) {
        if (connections[i]->connection_id == connection_id) {
            free(connections[i]);
            for (int j = i; j < connection_count - 1; j++) {
                connections[j] = connections[j + 1];
            }
            connection_count--;
            return;
        }
    }
}

// Problem: Simulate a simple connection pool
int main() {
    srand(time(NULL));

    for (int i = 0; i < 15; i++) {
        int id = rand() % 15;
        Connection *conn = get_connection(id);
        if (conn) {
            printf("Connection %d acquired\n", conn->connection_id);
        } else {
            printf("Failed to acquire connection %d\n", id);
        }
    }

    for (int i = 0; i < connection_count; i++) {
        release_connection(connections[i]->connection_id);
    }

    return 0;
}