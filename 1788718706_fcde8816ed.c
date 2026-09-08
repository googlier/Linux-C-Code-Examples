#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int id;
    int status;
} Connection;

typedef struct {
    Connection connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager *get_connection_manager() {
    static ConnectionManager *instance = NULL;
    if (instance == NULL) {
        instance = (ConnectionManager *)malloc(sizeof(ConnectionManager));
        instance->count = 0;
    }
    return instance;
}

Connection* acquire_connection() {
    ConnectionManager *manager = get_connection_manager();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count].id = manager->count + 1;
        manager->connections[manager->count].status = 1;
        manager->count++;
        return &manager->connections[manager->count - 1];
    }
    return NULL;
}

void release_connection(Connection *connection) {
    ConnectionManager *manager = get_connection_manager();
    for (int i = 0; i < manager->count; i++) {
        if (&manager->connections[i] == connection) {
            manager->connections[i].status = 0;
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    Connection *conn1 = acquire_connection();
    if (conn1 != NULL) {
        printf("Connection 1 acquired, ID: %d\n", conn1->id);
    } else {
        printf("No available connections\n");
    }

    Connection *conn2 = acquire_connection();
    if (conn2 != NULL) {
        printf("Connection 2 acquired, ID: %d\n", conn2->id);
    } else {
        printf("No available connections\n");
    }

    release_connection(conn1);
    printf("Connection 1 released\n");

    Connection *conn3 = acquire_connection();
    if (conn3 != NULL) {
        printf("Connection 3 acquired, ID: %d\n", conn3->id);
    } else {
        printf("No available connections\n");
    }

    return 0;
}