#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 5
static int connections[MAX_CONNECTIONS] = {0};
static int current_connection = 0;

int get_connection() {
    if (current_connection >= MAX_CONNECTIONS) {
        return -1;
    }
    return connections[current_connection++];
}

void release_connection(int conn) {
    if (conn < 0 || conn >= MAX_CONNECTIONS) {
        return;
    }
    connections[conn] = 0;
    while (current_connection > 0 && connections[current_connection - 1] == 0) {
        current_connection--;
    }
}

int main() {
    srand(time(0));
    int conn = get_connection();
    if (conn == -1) {
        printf("No available connections\n");
    } else {
        printf("Connection %d obtained\n", conn);
        // Simulate using connection
        sleep(1);
        release_connection(conn);
        printf("Connection %d released\n", conn);
    }
    return 0;
}