#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int id;
    char *data;
} Connection;

typedef struct {
    Connection *connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager *getConnectionManager() {
    static ConnectionManager manager = {{NULL}, 0};
    return &manager;
}

void addConnection(Connection *conn) {
    ConnectionManager *manager = getConnectionManager();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = conn;
    }
}

void removeConnection(Connection *conn) {
    ConnectionManager *manager = getConnectionManager();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == conn) {
            manager->connections[i] = NULL;
            for (int j = i; j < manager->count - 1; j++) {
                manager->connections[j] = manager->connections[j + 1];
            }
            manager->count--;
            break;
        }
    }
}

Connection* getConnection(int id) {
    ConnectionManager *manager = getConnectionManager();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i]->id == id) {
            return manager->connections[i];
        }
    }
    return NULL;
}

// Problem: Generate a random number between 1 and 100 and store it in a Connection data member

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100 + 1;

    Connection conn = {rand() % 1000, NULL};
    conn.data = (char *)malloc(10 * sizeof(char));
    sprintf(conn.data, "%d", randomNumber);

    addConnection(&conn);

    Connection *retrievedConn = getConnection(conn.id);
    if (retrievedConn != NULL) {
        printf("Retrieved Data: %s\n", retrievedConn->data);
    } else {
        printf("Connection not found\n");
    }

    removeConnection(&conn);
    free(conn.data);

    return 0;
}