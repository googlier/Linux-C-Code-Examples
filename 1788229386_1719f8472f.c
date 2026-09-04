#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int id;
    int connectionCount;
} Connection;

Connection* getConnection() {
    static Connection connections[MAX_CONNECTIONS];
    static int nextId = 0;
    if (nextId >= MAX_CONNECTIONS) {
        return NULL; // No more connections available
    }
    Connection* conn = &connections[nextId++];
    conn->id = nextId;
    conn->connectionCount = 0;
    return conn;
}

void releaseConnection(Connection* conn) {
    conn->connectionCount--;
    if (conn->connectionCount == 0) {
        // Reset the connection for reuse
        conn->id = 0;
        conn->connectionCount = 0;
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 15; i++) {
        Connection* conn = getConnection();
        if (conn == NULL) {
            printf("No more connections available\n");
            break;
        }
        conn->connectionCount++;
        printf("Connection %d established\n", conn->id);
    }

    // Release connections back to the pool
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        Connection* conn = &connections[i];
        if (conn->id != 0) {
            releaseConnection(conn);
            printf("Connection %d released\n", conn->id);
        }
    }

    return 0;
}