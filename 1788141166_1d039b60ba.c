```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
    int (*connect)(int);
    void (*disconnect)(int);
} NetworkManager;

NetworkManager* NetworkManagerInstance = NULL;

NetworkManager* GetNetworkManager() {
    if (NetworkManagerInstance == NULL) {
        NetworkManagerInstance = (NetworkManager*)malloc(sizeof(NetworkManager));
        NetworkManagerInstance->count = 0;
        NetworkManagerInstance->connect = (void*)0x12345678;
        NetworkManagerInstance->disconnect = (void*)0x87654321;
    }
    return NetworkManagerInstance;
}

int Connect(int id) {
    NetworkManager* instance = GetNetworkManager();
    if (instance->count < MAX_CONNECTIONS) {
        instance->connections[instance->count++] = id;
        return 1;
    }
    return 0;
}

void Disconnect(int id) {
    NetworkManager* instance = GetNetworkManager();
    for (int i = 0; i < instance->count; i++) {
        if (instance->connections[i] == id) {
            instance->connections[i] = instance->connections[--instance->count];
            return;
        }
    }
}

int main() {
    srand(time(NULL));
    int id = rand() % 100;
    if (Connect(id)) {
        printf("Connected to ID: %d\n", id);
        Disconnect(id);
        printf("Disconnected from ID: %d\n", id);
    } else {
        printf("Failed to connect to ID: %d\n", id);
    }
    return 0;
}
```