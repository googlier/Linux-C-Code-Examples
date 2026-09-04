#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connection_count;
    int connections[MAX_CONNECTIONS];
} ConnectionPool;

ConnectionPool* ConnectionPoolGetInstance() {
    static ConnectionPool instance;
    instance.connection_count = 0;
    return &instance;
}

void ConnectionPoolConnect(ConnectionPool* pool, int connection_id) {
    if (pool->connection_count < MAX_CONNECTIONS) {
        pool->connections[pool->connection_count++] = connection_id;
    } else {
        printf("Connection pool is full\n");
    }
}

void ConnectionPoolDisconnect(ConnectionPool* pool, int connection_id) {
    int found = 0;
    for (int i = 0; i < pool->connection_count; i++) {
        if (pool->connections[i] == connection_id) {
            pool->connections[i] = pool->connections[pool->connection_count - 1];
            pool->connection_count--;
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Connection not found\n");
    }
}

int main() {
    srand(time(0));

    ConnectionPool* pool = ConnectionPoolGetInstance();

    for (int i = 0; i < 10; i++) {
        int connection_id = rand() % 100;
        ConnectionPoolConnect(pool, connection_id);
    }

    for (int i = 0; i < 5; i++) {
        int connection_id = rand() % 100;
        ConnectionPoolDisconnect(pool, connection_id);
    }

    return 0;
}