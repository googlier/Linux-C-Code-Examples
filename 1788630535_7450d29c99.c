#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* GetConnectionManager() {
    static ConnectionManager manager = {0};
    return &manager;
}

int GetConnection() {
    ConnectionManager* manager = GetConnectionManager();
    if (manager->count >= MAX_CONNECTIONS) {
        return -1;
    }
    return manager->connections[manager->count++];
}

void ReleaseConnection(int conn) {
    ConnectionManager* manager = GetConnectionManager();
    int i;
    for (i = 0; i < manager->count; i++) {
        if (manager->connections[i] == conn) {
            manager->connections[i] = manager->connections[--manager->count];
            return;
        }
    }
}

// Problem: Implement a simple connection pool using the Singleton design pattern
int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        int conn = GetConnection();
        if (conn != -1) {
            printf("Got connection %d\n", conn);
        } else {
            printf("No available connections\n");
        }
    }

    for (int i = 0; i < 5; i++) {
        ReleaseConnection(i);
        printf("Released connection %d\n", i);
    }

    for (int i = 0; i < 10; i++) {
        int conn = GetConnection();
        if (conn != -1) {
            printf("Got connection %d\n", conn);
        } else {
            printf("No available connections\n");
        }
    }

    return 0;
}