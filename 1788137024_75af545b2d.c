```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* connectionManager = NULL;

ConnectionManager* getConnectionManager() {
    if (connectionManager == NULL) {
        connectionManager = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        connectionManager->count = 0;
    }
    return connectionManager;
}

int connect(int id) {
    ConnectionManager* manager = getConnectionManager();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count] = id;
        manager->count++;
        return 1;
    }
    return 0;
}

int disconnect(int id) {
    ConnectionManager* manager = getConnectionManager();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == id) {
            for (int j = i; j < manager->count - 1; j++) {
                manager->connections[j] = manager->connections[j + 1];
            }
            manager->count--;
            return 1;
        }
    }
    return 0;
}

// Random Programming Problem: Generate a random number between 1 and 100 and check if it's prime

int isPrime(int num) {
    if (num <= 1) return 0;
    if (num <= 3) return 1;
    if (num % 2 == 0 || num % 3 == 0) return 0;
    for (int i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0) return 0;
    }
    return 1;
}

int main() {
    srand(time(0));
    int randomNumber = rand() % 100 + 1;
    if (isPrime(randomNumber)) {
        connect(randomNumber);
        printf("Connection established with ID: %d\n", randomNumber);
    } else {
        disconnect(randomNumber);
        printf("Disconnected ID: %d\n", randomNumber);
    }
    return 0;
}
```