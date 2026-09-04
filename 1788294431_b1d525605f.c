#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct Connection {
    int id;
    struct Connection *next;
} Connection;

typedef struct ConnectionManager {
    Connection *head;
} ConnectionManager;

ConnectionManager* ConnectionManager_getInstance() {
    static ConnectionManager *instance = NULL;
    if (instance == NULL) {
        instance = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        instance->head = NULL;
    }
    return instance;
}

void ConnectionManager_addConnection(Connection *conn) {
    ConnectionManager *cm = ConnectionManager_getInstance();
    conn->next = cm->head;
    cm->head = conn;
}

void ConnectionManager_printConnections() {
    ConnectionManager *cm = ConnectionManager_getInstance();
    Connection *current = cm->head;
    printf("Connections:\n");
    while (current != NULL) {
        printf("ID: %d\n", current->id);
        current = current->next;
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        Connection *conn = (Connection*)malloc(sizeof(Connection));
        conn->id = rand() % 100;
        ConnectionManager_addConnection(conn);
    }

    ConnectionManager_printConnections();

    // Cleanup
    ConnectionManager *cm = ConnectionManager_getInstance();
    Connection *current = cm->head;
    Connection *temp;
    while (current != NULL) {
        temp = current;
        current = current->next;
        free(temp);
    }

    return 0;
}