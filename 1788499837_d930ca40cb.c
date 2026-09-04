#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
    int (*connect)(int);
} ConnectionManager;

ConnectionManager* ConnectionManagerInstance = NULL;

ConnectionManager* GetConnectionManager() {
    if (ConnectionManagerInstance == NULL) {
        ConnectionManagerInstance = (ConnectionManager*)malloc(sizeof(ConnectionManager));
        ConnectionManagerInstance->count = 0;
        ConnectionManagerInstance->connect = NULL;
    }
    return ConnectionManagerInstance;
}

int Connect(int id) {
    if (ConnectionManagerInstance->count < MAX_CONNECTIONS) {
        ConnectionManagerInstance->connections[ConnectionManagerInstance->count++] = id;
        printf("Connection %d established\n", id);
        return 1;
    } else {
        printf("Maximum connections reached\n");
        return 0;
    }
}

void Disconnect(int id) {
    for (int i = 0; i < ConnectionManagerInstance->count; i++) {
        if (ConnectionManagerInstance->connections[i] == id) {
            for (int j = i; j < ConnectionManagerInstance->count - 1; j++) {
                ConnectionManagerInstance->connections[j] = ConnectionManagerInstance->connections[j + 1];
            }
            ConnectionManagerInstance->count--;
            printf("Connection %d disconnected\n", id);
            return;
        }
    }
    printf("Connection %d not found\n", id);
}

int main() {
    srand(time(NULL));

    ConnectionManager* manager = GetConnectionManager();

    int ids[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    for (int i = 0; i < 10; i++) {
        Connect(ids[i]);
    }

    for (int i = 0; i < 5; i++) {
        Disconnect(rand() % 10 + 1);
    }

    return 0;
}