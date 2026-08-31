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
    int count;
} ConnectionPool;

Connection *createConnection(int id) {
    Connection *conn = (Connection *)malloc(sizeof(Connection));
    conn->id = id;
    conn->next = NULL;
    return conn;
}

ConnectionPool *createConnectionPool() {
    ConnectionPool *pool = (ConnectionPool *)malloc(sizeof(ConnectionPool));
    pool->head = NULL;
    pool->count = 0;
    return pool;
}

void addConnection(ConnectionPool *pool, Connection *conn) {
    if (pool->count < MAX_CONNECTIONS) {
        conn->next = pool->head;
        pool->head = conn;
        pool->count++;
    } else {
        printf("Maximum connections reached\n");
    }
}

Connection *getConnection(ConnectionPool *pool) {
    if (pool->count > 0) {
        Connection *conn = pool->head;
        pool->head = conn->next;
        pool->count--;
        return conn;
    } else {
        printf("No available connections\n");
        return NULL;
    }
}

void releaseConnection(ConnectionPool *pool, Connection *conn) {
    if (pool->count < MAX_CONNECTIONS) {
        conn->next = pool->head;
        pool->head = conn;
        pool->count++;
    } else {
        printf("Maximum connections reached, cannot release connection\n");
    }
}

int main() {
    srand(time(NULL));
    ConnectionPool *pool = createConnectionPool();

    for (int i = 0; i < 10; i++) {
        addConnection(pool, createConnection(i));
    }

    for (int i = 0; i < 10; i++) {
        Connection *conn = getConnection(pool);
        if (conn) {
            printf("Using connection %d\n", conn->id);
            releaseConnection(pool, conn);
        }
    }

    return 0;
}