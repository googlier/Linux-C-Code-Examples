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
    Connection *head;
    int size;
} ConnectionPool;

ConnectionPool *pool = NULL;

Connection* create_connection(int id) {
    Connection *conn = (Connection*)malloc(sizeof(Connection));
    conn->id = id;
    conn->next = NULL;
    return conn;
}

void init_connection_pool() {
    pool = (ConnectionPool*)malloc(sizeof(ConnectionPool));
    pool->head = NULL;
    pool->size = 0;
}

void add_connection_to_pool(Connection *conn) {
    if (pool->size < MAX_CONNECTIONS) {
        conn->next = pool->head;
        pool->head = conn;
        pool->size++;
    } else {
        printf("Connection pool is full\n");
    }
}

Connection* get_connection_from_pool() {
    if (pool->head != NULL) {
        Connection *conn = pool->head;
        pool->head = conn->next;
        pool->size--;
        return conn;
    } else {
        printf("No available connections in pool\n");
        return NULL;
    }
}

void free_connection_pool() {
    while (pool->head != NULL) {
        Connection *temp = pool->head;
        pool->head = temp->next;
        free(temp);
    }
    free(pool);
}

int main() {
    srand(time(NULL));
    init_connection_pool();

    for (int i = 0; i < 15; i++) {
        Connection *conn = create_connection(i);
        if (i < MAX_CONNECTIONS) {
            add_connection_to_pool(conn);
        } else {
            free(conn);
        }
    }

    for (int i = 0; i < 10; i++) {
        Connection *conn = get_connection_from_pool();
        if (conn != NULL) {
            printf("Connection ID: %d\n", conn->id);
            free(conn);
        }
    }

    free_connection_pool();
    return 0;
}