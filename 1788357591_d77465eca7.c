#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5
typedef struct ConnectionManager {
    int connections[MAX_CONNECTIONS];
    int count;
    struct ConnectionManager *instance;
} ConnectionManager;

ConnectionManager* get_instance() {
    static ConnectionManager instance = { {0}, 0, NULL };
    if (instance.instance == NULL) {
        instance.instance = &instance;
    }
    return instance.instance;
}

int get_connection() {
    ConnectionManager *instance = get_instance();
    if (instance->count < MAX_CONNECTIONS) {
        return instance->connections[instance->count++];
    }
    return -1;
}

// Problem: Implement a program to simulate a simple database connection pool
int main() {
    srand(time(0));

    for (int i = 0; i < 10; i++) {
        int conn = get_connection();
        if (conn != -1) {
            printf("Connection %d acquired\n", conn);
        } else {
            printf("No available connection\n");
        }
    }

    return 0;
}