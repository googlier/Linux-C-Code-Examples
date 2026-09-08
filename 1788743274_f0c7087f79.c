#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CLIENTS 5

typedef struct Client {
    int id;
    struct Client *next;
} Client;

typedef struct Singleton {
    Client *head;
} Singleton;

Singleton *get_instance() {
    static Singleton instance = {NULL};
    return &instance;
}

void add_client(int id) {
    Singleton *instance = get_instance();
    Client *new_client = (Client *)malloc(sizeof(Client));
    new_client->id = id;
    new_client->next = NULL;

    if (instance->head == NULL) {
        instance->head = new_client;
    } else {
        Client *current = instance->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_client;
    }
}

void print_clients() {
    Singleton *instance = get_instance();
    Client *current = instance->head;
    printf("Clients: ");
    while (current != NULL) {
        printf("%d ", current->id);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_CLIENTS; i++) {
        add_client(rand() % 100);
    }

    print_clients();

    return 0;
}