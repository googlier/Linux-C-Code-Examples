#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int id;
    int in_use;
} Connection;

Connection connections[MAX_CONNECTIONS];

Connection* get_connection() {
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (!connections[i].in_use) {
            connections[i].in_use = 1;
            return &connections[i];
        }
    }
    return NULL;
}

void release_connection(Connection* conn) {
    if (conn) {
        conn->in_use = 0;
    }
}

int main() {
    srand(time(NULL));

    // Simulate connection requests
    for (int i = 0; i < 15; i++) {
        Connection* conn = get_connection();
        if (conn) {
            printf("Connection %d granted\n", conn->id);
        } else {
            printf("No available connections\n");
        }
        sleep(rand() % 2); // Simulate variable time for connection requests
    }

    // Release all connections
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (connections[i].in_use) {
            release_connection(&connections[i]);
        }
    }

    return 0;
}