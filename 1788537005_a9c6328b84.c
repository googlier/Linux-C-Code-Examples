#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5
static int connections[MAX_CONNECTIONS];
static int next_connection = 0;

int get_connection() {
    if (next_connection >= MAX_CONNECTIONS) {
        return -1;
    }
    int connection = next_connection;
    next_connection = (next_connection + 1) % MAX_CONNECTIONS;
    return connection;
}

void release_connection(int connection) {
    if (connection < 0 || connection >= MAX_CONNECTIONS) {
        return;
    }
    next_connection = connection;
}

int main() {
    srand(time(NULL));

    int random_connection = get_connection();
    if (random_connection != -1) {
        printf("Connection %d acquired\n", random_connection);
        // Simulate some operations with the connection
        // ...

        release_connection(random_connection);
        printf("Connection %d released\n", random_connection);
    } else {
        printf("No available connections\n");
    }

    return 0;
}