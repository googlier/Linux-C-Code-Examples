```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct Connection {
    int id;
    struct Connection *next;
} Connection;

typedef struct ConnectionPool {
    Connection *head;
} ConnectionPool;

ConnectionPool *connectionPool = NULL;

Connection *createConnection(int id) {
    Connection *conn = (Connection *)malloc(sizeof(Connection));
    conn->id = id;
    conn->next = NULL;
    return conn;
}

void initializeConnectionPool() {
    if (connectionPool != NULL) return;

    connectionPool = (ConnectionPool *)malloc(sizeof(ConnectionPool));
    connectionPool->head = NULL;

    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        Connection *conn = createConnection(i);
        conn->next = connectionPool->head;
        connectionPool->head = conn;
    }
}

Connection *getConnection() {
    if (connectionPool == NULL || connectionPool->head == NULL) return NULL;

    Connection *conn = connectionPool->head;
    connectionPool->head = connectionPool->head->next;

    return conn;
}

void releaseConnection(Connection *conn) {
    conn->next = connectionPool->head;
    connectionPool->head = conn;
}

int main() {
    srand(time(NULL));
    initializeConnectionPool();

    for (int i = 0; i < 10; i++) {
        Connection *conn = getConnection();
        if (conn != NULL) {
            printf("Using connection %d\n", conn->id);
            releaseConnection(conn);
        } else {
            printf("No connections available\n");
        }
    }

    return 0;
}
```