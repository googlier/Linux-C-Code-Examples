#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connection_id;
    int is_connected;
} Connection;

Connection* connections[MAX_CONNECTIONS];

Connection* get_connection(int connection_id) {
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (connections[i] != NULL && connections[i]->connection_id == connection_id) {
            return connections[i];
        }
    }
    return NULL;
}

void release_connection(Connection* conn) {
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (connections[i] == conn) {
            connections[i] = NULL;
            break;
        }
    }
}

void initialize_connections() {
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        connections[i] = NULL;
    }
}

int main() {
    srand(time(NULL));
    initialize_connections();

    int connection_id = rand() % MAX_CONNECTIONS;
    Connection* conn = get_connection(connection_id);

    if (conn == NULL) {
        printf("No connection available\n");
    } else {
        printf("Using connection %d\n", conn->connection_id);
        release_connection(conn);
    }

    return 0;
}