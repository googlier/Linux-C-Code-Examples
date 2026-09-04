#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int id;
} Connection;

Connection* getConnection() {
    static Connection connections[MAX_CONNECTIONS];
    static int count = 0;

    if (count == MAX_CONNECTIONS) {
        printf("Max connections reached\n");
        return NULL;
    }

    connections[count].id = count + 1;
    count++;
    return &connections[count - 1];
}

void releaseConnection(Connection* conn) {
    int index = conn - getConnection();
    if (index < 0 || index >= MAX_CONNECTIONS) {
        printf("Invalid connection\n");
        return;
    }

    // Simulate releasing connection
    printf("Connection %d released\n", conn->id);
}

int main() {
    srand(time(0));

    for (int i = 0; i < MAX_CONNECTIONS + 1; i++) {
        Connection* conn = getConnection();
        if (conn != NULL) {
            printf("Connection %d acquired\n", conn->id);
        } else {
            printf("Failed to acquire connection\n");
        }
    }

    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        Connection* conn = getConnection();
        if (conn != NULL) {
            releaseConnection(conn);
        }
    }

    return 0;
}