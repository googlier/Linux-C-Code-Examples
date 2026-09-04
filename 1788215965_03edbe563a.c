#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionPool;

ConnectionPool* getInstance() {
    static ConnectionPool instance;
    return &instance;
}

void addConnection(int id) {
    ConnectionPool* pool = getInstance();
    if (pool->count < MAX_CONNECTIONS) {
        pool->connections[pool->count++] = id;
    }
}

void removeConnection(int id) {
    ConnectionPool* pool = getInstance();
    for (int i = 0; i < pool->count; i++) {
        if (pool->connections[i] == id) {
            for (int j = i; j < pool->count - 1; j++) {
                pool->connections[j] = pool->connections[j + 1];
            }
            pool->count--;
            break;
        }
    }
}

int getConnection() {
    ConnectionPool* pool = getInstance();
    if (pool->count > 0) {
        return pool->connections[--pool->count];
    }
    return -1;
}

// Problem: Implement a simple game where player can add and remove items to their inventory using a command line interface.
// Use Singleton Design Pattern for managing inventory.

int main() {
    srand(time(NULL));

    addConnection(1);
    addConnection(2);
    addConnection(3);

    int choice, id;
    while (1) {
        printf("\n1. Add Item\n2. Remove Item\n3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter Item ID: ");
                scanf("%d", &id);
                addConnection(id);
                break;
            case 2:
                printf("Enter Item ID: ");
                scanf("%d", &id);
                removeConnection(id);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}