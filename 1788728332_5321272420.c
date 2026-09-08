#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Design Pattern: Singleton
#define MAX_CONNECTIONS 5

typedef struct {
    int id;
    char *url;
} DatabaseConnection;

DatabaseConnection *connectionPool[MAX_CONNECTIONS] = { NULL };
int connectionCount = 0;

DatabaseConnection* getConnection() {
    if (connectionCount < MAX_CONNECTIONS) {
        DatabaseConnection *conn = malloc(sizeof(DatabaseConnection));
        conn->id = connectionCount;
        conn->url = "example.com";
        connectionPool[connectionCount++] = conn;
        return conn;
    } else {
        return NULL;
    }
}

void freeConnection(DatabaseConnection *conn) {
    int i;
    for (i = 0; i < connectionCount; i++) {
        if (connectionPool[i] == conn) {
            connectionPool[i] = NULL;
            free(conn);
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    int i;
    for (i = 0; i < 10; i++) {
        DatabaseConnection *conn = getConnection();
        if (conn != NULL) {
            printf("Connection %d acquired from pool\n", conn->id);
        } else {
            printf("No available connections\n");
        }
    }
    for (i = 0; i < connectionCount; i++) {
        if (connectionPool[i] != NULL) {
            freeConnection(connectionPool[i]);
        }
    }
    return 0;
}