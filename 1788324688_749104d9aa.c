#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 10

typedef struct {
    int connections[MAX_CONNECTIONS];
    int count;
    int (*connect)(int);
    int (*disconnect)(int);
} NetworkManager;

NetworkManager* NetworkManagerGetInstance() {
    static NetworkManager instance;
    static int initialized = 0;
    if (!initialized) {
        instance.count = 0;
        instance.connect = (int (*)(int))connect;
        instance.disconnect = (int (*)(int))disconnect;
        initialized = 1;
    }
    return &instance;
}

int connect(int id) {
    NetworkManager* manager = NetworkManagerGetInstance();
    if (manager->count < MAX_CONNECTIONS) {
        manager->connections[manager->count++] = id;
        return 0; // Success
    }
    return -1; // Failure
}

int disconnect(int id) {
    NetworkManager* manager = NetworkManagerGetInstance();
    for (int i = 0; i < manager->count; i++) {
        if (manager->connections[i] == id) {
            for (int j = i; j < manager->count - 1; j++) {
                manager->connections[j] = manager->connections[j + 1];
            }
            manager->count--;
            return 0; // Success
        }
    }
    return -1; // Failure
}

int main() {
    srand(time(NULL));
    NetworkManager* manager = NetworkManagerGetInstance();
    for (int i = 0; i < 15; i++) {
        int id = rand() % 100;
        if (manager->connect(id) == 0) {
            printf("Connected to id: %d\n", id);
        } else {
            printf("Failed to connect to id: %d\n", id);
        }
    }
    for (int i = 0; i < 15; i++) {
        int id = rand() % 100;
        if (manager->disconnect(id) == 0) {
            printf("Disconnected from id: %d\n", id);
        } else {
            printf("Failed to disconnect from id: %d\n", id);
        }
    }
    return 0;
}