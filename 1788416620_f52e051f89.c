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

ConnectionPool* get_connection_pool() {
    static ConnectionPool pool = {NULL, 0};
    return &pool;
}

Connection* get_connection() {
    ConnectionPool *pool = get_connection_pool();
    if (pool->count == MAX_CONNECTIONS) {
        return NULL;
    }
    Connection *conn = (Connection*)malloc(sizeof(Connection));
    conn->id = pool->count + 1;
    conn->next = pool->head;
    pool->head = conn;
    pool->count++;
    return conn;
}

void release_connection(Connection *conn) {
    ConnectionPool *pool = get_connection_pool();
    if (conn == NULL) {
        return;
    }
    Connection *current = pool->head;
    Connection *previous = NULL;
    while (current != NULL) {
        if (current == conn) {
            if (previous != NULL) {
                previous->next = current->next;
            } else {
                pool->head = current->next;
            }
            free(conn);
            pool->count--;
            return;
        }
        previous = current;
        current = current->next;
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        Connection *conn = get_connection();
        if (conn != NULL) {
            printf("Connection %d acquired\n", conn->id);
        } else {
            printf("No available connections\n");
        }
    }
    for (int i = 0; i < 5; i++) {
        Connection *conn = get_connection();
        if (conn != NULL) {
            printf("Connection %d acquired\n", conn->id);
        } else {
            printf("No available connections\n");
        }
    }
    for (int i = 0; i < 10; i++) {
        Connection *conn = get_connection();
        if (conn != NULL) {
            printf("Connection %d acquired\n", conn->id);
        } else {
            printf("No available connections\n");
        }
    }
    for (int i = 0; i < 5; i++) {
        Connection *conn = get_connection();
        if (conn != NULL) {
            printf("Connection %d acquired\n", conn->id);
        } else {
            printf("No available connections\n");
        }
    }
    return 0;
}