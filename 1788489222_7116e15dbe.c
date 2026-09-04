#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int id;
    int is_connected;
} Connection;

Connection* connections[MAX_CONNECTIONS];
int connection_count = 0;

Connection* get_connection() {
    if (connection_count < MAX_CONNECTIONS) {
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            if (connections[i] == NULL) {
                connections[i] = (Connection*)malloc(sizeof(Connection));
                connections[i]->id = i;
                connections[i]->is_connected = 1;
                connection_count++;
                return connections[i];
            }
        }
    }
    return NULL;
}

void release_connection(Connection* conn) {
    if (conn != NULL) {
        conn->is_connected = 0;
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        Connection* conn = get_connection();
        if (conn != NULL) {
            printf("Connection %d acquired\n", conn->id);
            release_connection(conn);
        } else {
            printf("No available connections\n");
        }
    }

    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (connections[i] != NULL) {
            free(connections[i]);
        }
    }

    return 0;
}