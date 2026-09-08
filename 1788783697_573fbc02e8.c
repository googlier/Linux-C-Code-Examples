#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
#define MAX_CONNECTIONS 10

typedef struct {
    int id;
    int connected;
} Connection;

typedef struct {
    Connection connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* ConnectionPoolInstance = NULL;

ConnectionPool* GetConnectionPoolInstance() {
    if (ConnectionPoolInstance == NULL) {
        ConnectionPoolInstance = (ConnectionPool*)malloc(sizeof(ConnectionPool));
        ConnectionPoolInstance->count = 0;
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            ConnectionPoolInstance->connections[i].id = i;
            ConnectionPoolInstance->connections[i].connected = 0;
        }
    }
    return ConnectionPoolInstance;
}

Connection* GetConnection() {
    ConnectionPool* pool = GetConnectionPoolInstance();
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (!pool->connections[i].connected) {
            pool->connections[i].connected = 1;
            return &pool->connections[i];
        }
    }
    return NULL;
}

void ReleaseConnection(Connection* conn) {
    conn->connected = 0;
}

int main() {
    srand(time(NULL));
    Connection* conn = GetConnection();
    if (conn != NULL) {
        printf("Connection ID: %d\n", conn->id);
        ReleaseConnection(conn);
    } else {
        printf("No available connections\n");
    }
    return 0;
}