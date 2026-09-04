#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5
static int connections = 0;

int get_connection() {
    if (connections >= MAX_CONNECTIONS) {
        fprintf(stderr, "Maximum connections reached\n");
        return -1;
    }
    connections++;
    return connections;
}

void release_connection() {
    if (connections <= 0) {
        fprintf(stderr, "No connections to release\n");
        return;
    }
    connections--;
}

// Problem: Implement a simple TCP client using the Singleton pattern to manage connections.

int main() {
    srand(time(0));
    int client_id = get_connection();
    if (client_id == -1) {
        return EXIT_FAILURE;
    }

    printf("Client connected, ID: %d\n", client_id);

    // Simulate some operations
    sleep(rand() % 5);

    release_connection();
    printf("Client disconnected, ID: %d\n", client_id);

    return EXIT_SUCCESS;
}