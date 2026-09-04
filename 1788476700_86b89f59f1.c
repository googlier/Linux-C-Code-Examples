#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CLIENTS 100

typedef struct {
    int client_id;
    char status;
} Client;

Client* client_db[MAX_CLIENTS];
int client_count = 0;

Client* get_client(int id) {
    for (int i = 0; i < client_count; i++) {
        if (client_db[i]->client_id == id) {
            return client_db[i];
        }
    }
    return NULL;
}

Client* create_client(int id) {
    if (client_count < MAX_CLIENTS) {
        Client* new_client = (Client*)malloc(sizeof(Client));
        new_client->client_id = id;
        new_client->status = 'A';
        client_db[client_count++] = new_client;
        return new_client;
    }
    return NULL;
}

// Command Pattern
typedef void (*Command)();

void connect_client(int id) {
    Client* client = get_client(id);
    if (client) {
        printf("Connecting client %d\n", client->client_id);
    } else {
        Client* new_client = create_client(id);
        if (new_client) {
            printf("Connecting new client %d\n", new_client->client_id);
        } else {
            printf("Client database is full\n");
        }
    }
}

void disconnect_client(int id) {
    Client* client = get_client(id);
    if (client) {
        client->status = 'D';
        printf("Disconnecting client %d\n", client->client_id);
    } else {
        printf("Client %d not found\n", id);
    }
}

Command client_commands[] = {
    connect_client,
    disconnect_client
};

// Main function
int main() {
    srand(time(NULL));

    int client_id = rand() % 100 + 1;
    int command_index = rand() % 2;

    client_commands[command_index](client_id);

    return 0;
}