#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct Connection {
    int id;
    int status;
} Connection;

typedef struct ConnectionManager {
    Connection connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* get_connection_manager() {
    static ConnectionManager* instance = NULL;
    if (instance == NULL) {
        instance = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        instance->count = 0;
    }
    return instance;
}

Connection* get_connection() {
    ConnectionManager* manager = get_connection_manager();
    if (manager->count < MAX_CONNECTIONS) {
        Connection* conn = &manager->connections[manager->count];
        conn->id = manager->count + 1;
        conn->status = 1;
        manager->count++;
        return conn;
    } else {
        return NULL;
    }
}

void release_connection(Connection* conn) {
    if (conn->status == 1) {
        conn->status = 0;
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 20; i++) {
        Connection* conn = get_connection();
        if (conn != NULL) {
            printf("Connection %d acquired\n", conn->id);
        } else {
            printf("No available connections\n");
        }
    }

    for (int i = 0; i < 10; i++) {
        Connection* conn = &get_connection_manager()->connections[i];
        if (conn->status == 1) {
            printf("Releasing connection %d\n", conn->id);
            release_connection(conn);
        }
    }

    for (int i = 0; i < 20; i++) {
        Connection* conn = get_connection();
        if (conn != NULL) {
            printf("Connection %d acquired\n", conn->id);
        } else {
            printf("No available connections\n");
        }
    }

    return 0;
}