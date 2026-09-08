#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
} ConnectionManager;

ConnectionManager* getInstance() {
    static ConnectionManager* instance = NULL;
    if (instance == NULL) {
        instance = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        instance->count = 0;
    }
    return instance;
}

int addConnection(int connectionId) {
    ConnectionManager* manager = getInstance();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = connectionId;
        return 1;
    }
    return 0;
}

int removeConnection(int connectionId) {
    ConnectionManager* manager = getInstance();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == connectionId) {
            for (int j = i; j < manager->count - 1; j++) {
                manager->connections[j] = manager->connections[j + 1];
            }
            manager->count--;
            return 1;
        }
    }
    return 0;
}

// Problem: Generate a random number between 1 and 100 and try to connect it to a server. If the connection is successful, remove it after 5 seconds.
int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100 + 1;

    if (addConnection(randomNumber)) {
        printf("Connection to %d successful\n", randomNumber);
        sleep(5);
        if (removeConnection(randomNumber)) {
            printf("Connection to %d removed\n", randomNumber);
        } else {
            printf("Failed to remove connection to %d\n", randomNumber);
        }
    } else {
        printf("Failed to connect to %d\n", randomNumber);
    }

    return 0;
}