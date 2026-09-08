#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* get_connection_manager() {
    static ConnectionManager manager = { {0}, 0 };
    return &manager;
}

int get_connection() {
    ConnectionManager* manager = get_connection_manager();
    if (manager->count >= MAX_CONNECTIONS) {
        printf("No more connections available.\n");
        return -1;
    }
    manager->connections[manager->count++] = manager->count;
    return manager->count - 1;
}

void release_connection(int connection_id) {
    ConnectionManager* manager = get_connection_manager();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == connection_id) {
            manager->connections[i] = manager->connections[--manager->count];
            return;
        }
    }
    printf("Invalid connection ID.\n");
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 15; i++) {
        int conn = get_connection();
        if (conn != -1) {
            printf("Connection %d obtained\n", conn);
        }
    }

    for (int i = 0; i < 5; i++) {
        int conn_id = rand() % MAX_CONNECTIONS;
        release_connection(conn_id);
        printf("Connection %d released\n", conn_id);
    }

    return 0;
}