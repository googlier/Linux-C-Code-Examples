#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
    int (*connect)(int);
    int (*disconnect)(int);
    int (*isConnected)(int);
} NetworkManager;

NetworkManager* networkManager = NULL;

NetworkManager* getNetworkManager() {
    if (networkManager == NULL) {
        networkManager = (NetworkManager*)malloc(sizeof(NetworkManager));
        networkManager->count = 0;
        networkManager->connect = &connect;
        networkManager->disconnect = &disconnect;
        networkManager->isConnected = &isConnected;
    }
    return networkManager;
}

int connect(int connectionId) {
    if (networkManager->count < MAX_CONNECTIONS) {
        networkManager->connections[networkManager->count++] = connectionId;
        return 1;
    }
    return 0;
}

int disconnect(int connectionId) {
    for (int i = 0; i < networkManager->count; i++) {
        if (networkManager->connections[i] == connectionId) {
            networkManager->connections[i] = networkManager->connections[--networkManager->count];
            return 1;
        }
    }
    return 0;
}

int isConnected(int connectionId) {
    for (int i = 0; i < networkManager->count; i++) {
        if (networkManager->connections[i] == connectionId) {
            return 1;
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));
    NetworkManager* nm = getNetworkManager();

    int connectionId = rand() % 100;
    if (nm->connect(connectionId)) {
        printf("Connected to %d\n", connectionId);
        if (nm->isConnected(connectionId)) {
            printf("%d is connected\n", connectionId);
        }
        nm->disconnect(connectionId);
        printf("Disconnected from %d\n", connectionId);
    } else {
        printf("Failed to connect to %d\n", connectionId);
    }

    return 0;
}