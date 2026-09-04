#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_CLIENTS 100
typedef struct Client {
    int id;
    struct Client* next;
} Client;

typedef struct ClientList {
    Client* head;
    Client* tail;
} ClientList;

ClientList* clientList;

Client* createClient(int id) {
    Client* client = (Client*)malloc(sizeof(Client));
    client->id = id;
    client->next = NULL;
    return client;
}

ClientList* createClientList() {
    ClientList* list = (ClientList*)malloc(sizeof(ClientList));
    list->head = list->tail = NULL;
    return list;
}

void addClient(ClientList* list, Client* client) {
    if (list->head == NULL) {
        list->head = list->tail = client;
    } else {
        list->tail->next = client;
        list->tail = client;
    }
}

Client* getClient(ClientList* list, int id) {
    Client* current = list->head;
    while (current != NULL) {
        if (current->id == id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

void freeClientList(ClientList* list) {
    Client* current = list->head;
    Client* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    free(list);
}

int main() {
    srand(time(NULL));
    clientList = createClientList();

    for (int i = 0; i < MAX_CLIENTS; i++) {
        Client* client = createClient(rand() % MAX_CLIENTS);
        addClient(clientList, client);
    }

    for (int i = 0; i < MAX_CLIENTS; i++) {
        Client* client = getClient(clientList, rand() % MAX_CLIENTS);
        if (client != NULL) {
            printf("Client ID: %d\n", client->id);
        }
    }

    freeClientList(clientList);
    return 0;
}