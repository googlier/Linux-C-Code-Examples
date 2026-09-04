#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int id;
    int is_connected;
} Connection;

Connection* connection_pool[MAX_CONNECTIONS];

Connection* getConnection() {
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (connection_pool[i] == NULL) {
            connection_pool[i] = (Connection*)malloc(sizeof(Connection));
            connection_pool[i]->id = i;
            connection_pool[i]->is_connected = 1;
            return connection_pool[i];
        }
    }
    return NULL;
}

void releaseConnection(Connection* conn) {
    if (conn != NULL && conn->id >= 0 && conn->id < MAX_CONNECTIONS) {
        connection_pool[conn->id] = NULL;
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        Connection* conn = getConnection();
        if (conn != NULL) {
            printf("Connection %d obtained\n", conn->id);
            if (rand() % 2 == 0) {
                releaseConnection(conn);
                printf("Connection %d released\n", conn->id);
            }
        } else {
            printf("No available connections\n");
        }
    }
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (connection_pool[i] != NULL) {
            free(connection_pool[i]);
        }
    }
    return 0;
}