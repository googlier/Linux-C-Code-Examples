```c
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
    ClientManager* instance = getInstance();
    if (instance->count < MAX_CLIENTS) {
        instance->clients[instance->count++] = clientID;
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 20; i++) {
        addClient(rand() % 100);
    }

    ClientManager* instance = getInstance();
    printf("Current clients: ");
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->clients[i]);
    }
    printf("\n");

    return 0;
}
```