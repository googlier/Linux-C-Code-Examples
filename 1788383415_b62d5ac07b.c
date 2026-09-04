#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int id;
    int status;
} Connection;

Connection* connection_pool[MAX_CONNECTIONS];
int connection_count = 0;

Connection* get_connection() {
    if (connection_count < MAX_CONNECTIONS) {
        Connection* conn = (Connection*)malloc(sizeof(Connection));
        conn->id = connection_count++;
        conn->status = 1;
        connection_pool[conn->id] = conn;
        return conn;
    } else {
        return NULL;
    }
}

void release_connection(Connection* conn) {
    conn->status = 0;
}

void print_connection_status() {
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (connection_pool[i] != NULL) {
            printf("Connection %d: Status %d\n", connection_pool[i]->id, connection_pool[i]->status);
        }
    }
}

int main() {
    srand(time(0));

    for (int i = 0; i < 15; i++) {
        Connection* conn = get_connection();
        if (conn != NULL) {
            printf("Acquired connection %d\n", conn->id);
        } else {
            printf("No available connections\n");
        }
    }

    print_connection_status();

    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (connection_pool[i] != NULL) {
            release_connection(connection_pool[i]);
            free(connection_pool[i]);
        }
    }

    return 0;
}