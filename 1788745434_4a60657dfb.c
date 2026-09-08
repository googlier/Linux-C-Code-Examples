#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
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

int getConnection() {
    ConnectionManager* manager = getInstance();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = rand() % 100;
        return manager->connections[manager->count - 1];
    }
    return -1;
}

void freeInstance() {
    ConnectionManager* manager = getInstance();
    free(manager);
}

int main() {
    srand(time(NULL));

    int connection1 = getConnection();
    int connection2 = getConnection();
    int connection3 = getConnection();

    printf("Connection 1: %d\n", connection1);
    printf("Connection 2: %d\n", connection2);
    printf("Connection 3: %d\n", connection3);

    freeInstance();

    return 0;
}