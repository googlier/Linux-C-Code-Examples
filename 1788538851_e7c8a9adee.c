#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Design Pattern: Singleton
#define MAX_CONNECTIONS 5

typedef struct {
    int id;
    char data[100];
} Connection;

typedef struct {
    Connection connections[MAX_CONNECTIONS];
    int count;
    int next_id;
} ConnectionManager;

ConnectionManager* get_connection_manager() {
    static ConnectionManager *instance = NULL;
    if (instance == NULL) {
        instance = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        instance->count = 0;
        instance->next_id = 1;
    }
    return instance;
}

Connection* create_connection() {
    ConnectionManager *manager = get_connection_manager();
    if (manager->count >= MAX_CONNECTIONS) {
        printf("Maximum connections reached\n");
        return NULL;
    }
    Connection *new_connection = &manager->connections[manager->count++];
    new_connection->id = manager->next_id++;
    strcpy(new_connection->data, "Default Data");
    return new_connection;
}

void free_connection(Connection *conn) {
    // Simulate freeing connection
    printf("Connection %d freed\n", conn->id);
}

int main() {
    Connection *conn1 = create_connection();
    Connection *conn2 = create_connection();

    if (conn1 != NULL) {
        free_connection(conn1);
    }
    if (conn2 != NULL) {
        free_connection(conn2);
    }

    return 0;
}