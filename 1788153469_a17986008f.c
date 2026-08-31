#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10
typedef struct Connection {
    int id;
    struct Connection* next;
} Connection;

typedef struct ConnectionPool {
    Connection* head;
    int count;
} ConnectionPool;

ConnectionPool* getConnectionPool() {
    static ConnectionPool pool = {NULL, 0};
    return &pool;
}

Connection* getConnection() {
    ConnectionPool* pool = getConnectionPool();
    if (pool->count == MAX_CONNECTIONS) {
        return NULL;
    }

    Connection* conn = (Connection*)malloc(sizeof(Connection));
    if (!conn) {
        return NULL;
    }

    conn->id = pool->count + 1;
    conn->next = pool->head;
    pool->head = conn;
    pool->count++;
    return conn;
}

void releaseConnection(Connection* conn) {
    ConnectionPool* pool = getConnectionPool();
    if (conn == NULL || pool->head == NULL) {
        return;
    }

    if (pool->head == conn) {
        pool->head = conn->next;
    } else {
        Connection* temp = pool->head;
        while (temp->next != conn) {
            temp = temp->next;
        }
        temp->next = conn->next;
    }

    free(conn);
    pool->count--;
}

int main() {
    srand(time(NULL));

    Connection* conn = getConnection();
    if (conn) {
        printf("Connection ID: %d\n", conn->id);
        releaseConnection(conn);
    } else {
        printf("No available connections\n");
    }

    return 0;
}