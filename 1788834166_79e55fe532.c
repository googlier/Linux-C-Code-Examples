#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* getInstance() {
    static ConnectionPool instance;
    if (instance.count < MAX_CONNECTIONS) {
        instance.connections[instance.count++] = rand() % 100;
    }
    return &instance;
}

void printConnections() {
    ConnectionPool* pool = getInstance();
    printf("Connections: ");
    for (int i = 0; i < pool->count; i++) {
        printf("%d ", pool->connections[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    for (int i = 0; i < 15; i++) {
        printConnections();
    }
    return 0;
}