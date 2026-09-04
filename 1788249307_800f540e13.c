#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct Connection {
    int id;
    struct Connection *next;
} Connection;

typedef struct ConnectionManager {
    Connection *head;
    Connection *tail;
    int count;
} ConnectionManager;

ConnectionManager *connectionManager = NULL;

ConnectionManager *getConnectionManager() {
    if (connectionManager == NULL) {
        connectionManager = (ConnectionManager *)malloc(sizeof(ConnectionManager));
        connectionManager->head = NULL;
        connectionManager->tail = NULL;
        connectionManager->count = 0;
    }
    return connectionManager;
}

Connection *getConnection() {
    ConnectionManager *manager = getConnectionManager();
    if (manager->count < MAX_CONNECTIONS) {
        Connection *conn = (Connection *)malloc(sizeof(Connection));
        conn->id = manager->count + 1;
        conn->next = NULL;
        if (manager->head == NULL) {
            manager->head = conn;
            manager->tail = conn;
        } else {
            manager->tail->next = conn;
            manager->tail = conn;
        }
        manager->count++;
        return conn;
    } else {
        printf("Max connections reached\n");
        return NULL;
    }
}

void freeConnection(Connection *conn) {
    if (conn != NULL) {
        free(conn);
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        Connection *conn = getConnection();
        if (conn != NULL) {
            printf("Connection %d allocated\n", conn->id);
        }
        // Simulate using the connection for a while
        sleep(rand() % 2);
        freeConnection(conn);
    }
    return 0;
}