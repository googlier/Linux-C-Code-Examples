#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5
typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* get_connection_pool() {
    static ConnectionPool pool;
    static int initialized = 0;
    if (!initialized) {
        pool.count = 0;
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            pool.connections[i] = i + 1;
        }
        initialized = 1;
    }
    return &pool;
}

int get_connection() {
    ConnectionPool* pool = get_connection_pool();
    if (pool->count > 0) {
        int connection = pool->connections[pool->count - 1];
        pool->count--;
        return connection;
    } else {
        printf("No available connections\n");
        return -1;
    }
}

void release_connection(int connection) {
    ConnectionPool* pool = get_connection_pool();
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count] = connection;
        pool->count++;
    } else {
        printf("Connection pool is full\n");
    }
}

// Problem: Implement a simple database connection pool using the Singleton design pattern
// The program should be able to get and release database connections

int main() {
    srand(time(NULL));

    // Get 3 connections
    for (int i = 0; i < 3; i++) {
        int connection = get_connection();
        if (connection != -1) {
            printf("Got connection %d\n", connection);
        }
    }

    // Release 2 connections
    for (int i = 0; i < 2; i++) {
        int connection = rand() % MAX_CONNECTIONS + 1;
        release_connection(connection);
        printf("Released connection %d\n", connection);
    }

    // Try to get more connections
    for (int i = 0; i < 3; i++) {
        int connection = get_connection();
        if (connection != -1) {
            printf("Got connection %d\n", connection);
        }
    }

    return 0;
}