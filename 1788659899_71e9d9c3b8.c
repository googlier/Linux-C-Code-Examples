#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connection_id;
    int is_active;
} Connection;

typedef struct {
    Connection connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* get_connection_manager() {
    static ConnectionManager manager = {0};
    return &manager;
}

Connection* get_connection() {
    ConnectionManager* manager = get_connection_manager();
    if (manager->count >= MAX_CONNECTIONS) {
        printf("Max connections reached\n");
        return NULL;
    }
    Connection* connection = &manager->connections[manager->count++];
    connection->connection_id = rand() % 1000;
    connection->is_active = 1;
    return connection;
}

void release_connection(Connection* connection) {
    if (connection->is_active) {
        connection->is_active = 0;
        printf("Connection %d released\n", connection->connection_id);
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        Connection* conn = get_connection();
        if (conn) {
            printf("Got connection %d\n", conn->connection_id);
        } else {
            printf("Failed to get connection\n");
        }
    }

    for (int i = 0; i < 5; i++) {
        Connection* conn = get_connection();
        if (conn) {
            printf("Got connection %d\n", conn->connection_id);
        } else {
            printf("Failed to get connection\n");
        }
    }

    for (int i = 0; i < 10; i++) {
        Connection* conn = get_connection_manager()->connections;
        while (conn && conn->is_active) {
            release_connection(conn);
            conn++;
        }
    }

    return 0;
}