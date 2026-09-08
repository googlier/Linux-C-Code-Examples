#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
    int (*connect)(int);
} ConnectionManager;

ConnectionManager* getInstance() {
    static ConnectionManager instance;
    static int initialized = 0;
    if (!initialized) {
        instance.count = 0;
        instance.connect = (int (*)(int))malloc(sizeof(int (*)(int)));
        *instance.connect = connect;
        initialized = 1;
    }
    return &instance;
}

int connect(int id) {
    if (getInstance()->count < MAX_CONNECTIONS) {
        getInstance()->connections[getInstance()->count++] = id;
        return 0;
    }
    return -1;
}

// Problem: Implement a function to simulate a connection request to a server
// The function should use a singleton pattern to manage a maximum of 5 connections
// If the maximum connections are reached, it should return an error

int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        int result = connect(rand() % 100);
        if (result == 0) {
            printf("Connection %d successful\n", i);
        } else {
            printf("Connection %d failed (max connections reached)\n", i);
        }
    }
    return 0;
}