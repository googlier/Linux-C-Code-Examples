#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* get_connection_manager() {
    static ConnectionManager instance;
    if (instance.count == 0) {
        instance.count = 1;
    }
    return &instance;
}

int get_connection() {
    ConnectionManager* manager = get_connection_manager();
    if (manager->count > MAX_CONNECTIONS) {
        return -1;
    }
    return manager->connections[manager->count++];
}

void release_connection(int conn) {
    ConnectionManager* manager = get_connection_manager();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == conn) {
            manager->connections[i] = manager->connections[--manager->count];
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    int conn1 = get_connection();
    if (conn1 != -1) {
        printf("Connection 1 acquired\n");
        // Simulate some work with the connection
        sleep(rand() % 5);
        release_connection(conn1);
        printf("Connection 1 released\n");
    } else {
        printf("No available connections\n");
    }
    return 0;
}