#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* ConnectionManagerGetInstance() {
    static ConnectionManager instance;
    static int firstTime = 1;
    if (firstTime) {
        instance.count = 0;
        firstTime = 0;
    }
    return &instance;
}

int ConnectionManagerGetConnection() {
    ConnectionManager* manager = ConnectionManagerGetInstance();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = manager->count;
        return manager->count;
    }
    return -1;
}

void ConnectionManagerFreeConnection(int connection) {
    ConnectionManager* manager = ConnectionManagerGetInstance();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == connection) {
            manager->connections[i] = manager->connections[--manager->count];
            return;
        }
    }
}

// Problem: Implement a simple random number generator using the Singleton design pattern
// The generator should generate a random number between 1 and 100

int randomNumberGenerator() {
    int connection = ConnectionManagerGetConnection();
    if (connection == -1) {
        printf("No available connections\n");
        return -1;
    }
    int randomNumber = rand() % 100 + 1;
    ConnectionManagerFreeConnection(connection);
    return randomNumber;
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        printf("Random Number: %d\n", randomNumberGenerator());
    }
    return 0;
}