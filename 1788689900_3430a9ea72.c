#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int id;
    int is_connected;
} Connection;

Connection* ConnectionManager = NULL;

Connection* GetConnection() {
    if (ConnectionManager == NULL) {
        ConnectionManager = (Connection*)malloc(sizeof(Connection) * MAX_CONNECTIONS);
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            ConnectionManager[i].id = i;
            ConnectionManager[i].is_connected = 0;
        }
    }

    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (!ConnectionManager[i].is_connected) {
            ConnectionManager[i].is_connected = 1;
            return &ConnectionManager[i];
        }
    }

    return NULL;
}

void ReleaseConnection(Connection* conn) {
    if (conn != NULL) {
        conn->is_connected = 0;
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        Connection* conn = GetConnection();
        if (conn != NULL) {
            printf("Connection %d obtained\n", conn->id);
        } else {
            printf("No free connections available\n");
        }
    }

    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        ReleaseConnection(&ConnectionManager[i]);
    }

    free(ConnectionManager);

    return 0;
}