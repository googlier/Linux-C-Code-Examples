#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct Connection {
    int id;
    struct Connection *next;
} Connection;

typedef struct ConnectionPool {
    int size;
    Connection *head;
} ConnectionPool;

ConnectionPool *pool = NULL;

Connection* create_connection(int id) {
    Connection *conn = (Connection*) malloc(sizeof(Connection));
    conn->id = id;
    conn->next = NULL;
    return conn;
}

ConnectionPool* create_pool() {
    ConnectionPool *p = (ConnectionPool*) malloc(sizeof(ConnectionPool));
    p->size = 0;
    p->head = NULL;
    return p;
}

void add_connection(ConnectionPool *p, Connection *conn) {
    if (p->size >= MAX_CONNECTIONS) {
        printf("Connection pool is full\n");
        return;
    }
    conn->next = p->head;
    p->head = conn;
    p->size++;
}

Connection* get_connection() {
    if (pool == NULL || pool->size == 0) {
        printf("No available connections\n");
        return NULL;
    }
    Connection *conn = pool->head;
    pool->head = pool->head->next;
    pool->size--;
    return conn;
}

void release_connection(Connection *conn) {
    add_connection(pool, conn);
}

int main() {
    srand(time(NULL));
    pool = create_pool();

    for (int i = 0; i < 5; i++) {
        Connection *conn = get_connection();
        if (conn != NULL) {
            printf("Using connection %d\n", conn->id);
            release_connection(conn);
        }
    }

    for (int i = 0; i < 5; i++) {
        Connection *conn = get_connection();
        if (conn != NULL) {
            printf("Using connection %d\n", conn->id);
            release_connection(conn);
        }
    }

    for (int i = 0; i < 5; i++) {
        add_connection(pool, create_connection(i));
    }

    Connection *conn = get_connection();
    if (conn != NULL) {
        printf("Using connection %d\n", conn->id);
        release_connection(conn);
    }

    return 0;
}