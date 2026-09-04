#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct Connection {
    int id;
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
        Connection* conn = &manager->connections[manager->count++];
        conn->id = rand() % 1000;
        return conn;
    }
    return NULL;
}

void release_connection(Connection* conn) {
    ConnectionManager* manager = get_connection_manager();
    for (int i = 0; i < manager->count; i++) {
        if (&manager->connections[i] == conn) {
            manager->count--;
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    Connection* conn1 = get_connection();
    Connection* conn2 = get_connection();

    printf("Connection 1 ID: %d\n", conn1->id);
    printf("Connection 2 ID: %d\n", conn2->id);

    release_connection(conn1);
    release_connection(conn2);

    return 0;
}