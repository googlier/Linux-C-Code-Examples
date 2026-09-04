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

ConnectionPool *createConnectionPool() {
    ConnectionPool *pool = (ConnectionPool *)malloc(sizeof(ConnectionPool));
    pool->head = NULL;
    pool->count = 0;
    return pool;
}

Connection *createConnection(int id) {
    Connection *conn = (Connection *)malloc(sizeof(Connection));
    conn->id = id;
    conn->next = NULL;
    return conn;
}

void addConnection(ConnectionPool *pool, Connection *conn) {
    if (pool->count < MAX_CONNECTIONS) {
        conn->next = pool->head;
        pool->head = conn;
        pool->count++;
    } else {
        printf("Connection pool is full\n");
    }
}

Connection *getConnection(ConnectionPool *pool) {
    if (pool->count > 0) {
        Connection *conn = pool->head;
        pool->head = pool->head->next;
        pool->count--;
        return conn;
    } else {
        printf("No available connections\n");
        return NULL;
    }
}

void destroyConnectionPool(ConnectionPool *pool) {
    Connection *current = pool->head;
    Connection *next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    free(pool);
}

int main() {
    srand(time(NULL));
    ConnectionPool *pool = createConnectionPool();
    
    for (int i = 0; i < 10; i++) {
        Connection *conn = createConnection(rand() % 100);
        addConnection(pool, conn);
    }
    
    for (int i = 0; i < 5; i++) {
        Connection *conn = getConnection(pool);
        if (conn != NULL) {
            printf("Using connection %d\n", conn->id);
            free(conn);
        }
    }
    
    destroyConnectionPool(pool);
    return 0;
}