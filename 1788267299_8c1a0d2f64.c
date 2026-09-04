#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CLIENTS 10

typedef struct {
    int id;
    char name[50];
} Client;

Client* clientPool[MAX_CLIENTS];
int clientCount = 0;

Client* ClientManager_getClient(int id) {
    for (int i = 0; i < clientCount; i++) {
        if (clientPool[i]->id == id) {
            return clientPool[i];
        }
    }
    return NULL;
}

Client* ClientManager_getNewClient(int id, char* name) {
    if (clientCount < MAX_CLIENTS) {
        Client* client = (Client*)malloc(sizeof(Client));
        client->id = id;
        strcpy(client->name, name);
        clientPool[clientCount++] = client;
        return client;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int id = rand() % 100;
    char name[50];
    sprintf(name, "Client-%d", id);

    Client* client = ClientManager_getClient(id);
    if (client == NULL) {
        client = ClientManager_getNewClient(id, name);
    }

    if (client != NULL) {
        printf("Client ID: %d, Name: %s\n", client->id, client->name);
    } else {
        printf("Failed to get client\n");
    }

    return 0;
}