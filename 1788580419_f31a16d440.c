#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct DatabaseConnection {
    int id;
    struct DatabaseConnection *next;
} DatabaseConnection;

DatabaseConnection *connectionPool[MAX_CONNECTIONS] = {NULL};
int poolSize = 0;

DatabaseConnection* getConnection() {
    for (int i = 0; i < poolSize; i++) {
        if (connectionPool[i] == NULL) {
            connectionPool[i] = (DatabaseConnection*)malloc(sizeof(DatabaseConnection));
            connectionPool[i]->id = i;
            connectionPool[i]->next = NULL;
            return connectionPool[i];
        }
    }
    return NULL;
}

void releaseConnection(DatabaseConnection *conn) {
    for (int i = 0; i < poolSize; i++) {
        if (connectionPool[i] == conn) {
            connectionPool[i] = NULL;
            return;
        }
    }
}

// Problem: Implement a function to simulate database operations using a connection pool
// The function should use the Singleton design pattern to manage database connections
// It should return a connection if available, otherwise return NULL
// The function should also release the connection when it is no longer needed

int main() {
    srand(time(NULL));

    // Simulate database operations
    for (int i = 0; i < 10; i++) {
        DatabaseConnection *conn = getConnection();
        if (conn != NULL) {
            printf("Connection %d acquired\n", conn->id);
            // Perform database operation
            releaseConnection(conn);
            printf("Connection %d released\n", conn->id);
        } else {
            printf("No available connections\n");
        }
    }

    // Clean up
    for (int i = 0; i < poolSize; i++) {
        if (connectionPool[i] != NULL) {
            free(connectionPool[i]);
        }
    }

    return 0;
}