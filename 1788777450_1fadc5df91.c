#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} DatabaseConnectionPool;

DatabaseConnectionPool* db_pool = NULL;

DatabaseConnectionPool* get_db_pool() {
    if (db_pool == NULL) {
        db_pool = (DatabaseConnectionPool*)malloc(sizeof(DatabaseConnectionPool));
        db_pool->count = 0;
    }
    return db_pool;
}

int get_connection() {
    DatabaseConnectionPool* pool = get_db_pool();
    if (pool->count < MAX_CONNECTIONS) {
        int conn = rand() % 1000;
        pool->connections[pool->count++] = conn;
        return conn;
    }
    return -1; // No more connections available
}

void release_connection(int conn) {
    DatabaseConnectionPool* pool = get_db_pool();
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == conn) {
            pool->connections[i] = pool->connections[pool->count - 1];
            pool->count--;
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        int conn = get_connection();
        if (conn != -1) {
            printf("Acquired connection %d\n", conn);
        } else {
            printf("No available connections\n");
        }
    }

    for (int i = 0; i < 5; i++) {
        release_connection(rand() % 1000);
    }

    return 0;
}