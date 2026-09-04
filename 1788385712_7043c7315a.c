#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct DatabaseConnection {
    int id;
    struct DatabaseConnection *next;
} DatabaseConnection;

DatabaseConnection *connection_pool[MAX_CONNECTIONS] = {NULL};
DatabaseConnection *free_head = NULL;

DatabaseConnection* get_connection() {
    if (free_head == NULL) {
        if (connection_pool[0] != NULL) {
            DatabaseConnection *temp = connection_pool[0];
            connection_pool[0] = connection_pool[1];
            connection_pool[1] = connection_pool[2];
            connection_pool[2] = connection_pool[3];
            connection_pool[3] = connection_pool[4];
            connection_pool[4] = NULL;
            return temp;
        }
        return NULL;
    } else {
        DatabaseConnection *temp = free_head;
        free_head = free_head->next;
        return temp;
    }
}

void release_connection(DatabaseConnection *conn) {
    conn->next = free_head;
    free_head = conn;
}

void initialize_connection_pool() {
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        connection_pool[i] = (DatabaseConnection*)malloc(sizeof(DatabaseConnection));
        connection_pool[i]->id = i;
        connection_pool[i]->next = (i == 0) ? free_head : connection_pool[i - 1];
        free_head = connection_pool[i];
    }
}

int main() {
    srand(time(NULL));
    initialize_connection_pool();

    for (int i = 0; i < 10; i++) {
        DatabaseConnection *conn = get_connection();
        if (conn != NULL) {
            printf("Connection %d used\n", conn->id);
            release_connection(conn);
        } else {
            printf("No available connections\n");
        }
    }

    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        free(connection_pool[i]);
    }

    return 0;
}