#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CLIENTS 10

typedef struct {
    int clients[MAX_CLIENTS];
    int count;
} ClientManager;

ClientManager *clientManager = NULL;

ClientManager* getInstance() {
    if (clientManager == NULL) {
        clientManager = (ClientManager*)malloc(sizeof(ClientManager));
        clientManager->count = 0;
    }
    return clientManager;
}

void addClient(int clientID) {
    if (getInstance()->count < MAX_CLIENTS) {
        getInstance()->clients[getInstance()->count++] = clientID;
    }
}

void displayClients() {
    ClientManager *manager = getInstance();
    for (int i = 0; i < manager->count; i++) {
        printf("Client ID: %d\n", manager->clients[i]);
    }
}

int main() {
    srand(time(0));
    for (int i = 0; i < 15; i++) {
        addClient(rand() % 100);
    }
    displayClients();
    return 0;
}