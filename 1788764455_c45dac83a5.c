#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CLIENTS 5
typedef struct {
    int id;
    char name[100];
} Client;

Client* clients[MAX_CLIENTS];
int client_count = 0;

Client* getClient(int id) {
    for (int i = 0; i < client_count; i++) {
        if (clients[i]->id == id) {
            return clients[i];
        }
    }
    return NULL;
}

void addClient(int id, char* name) {
    if (client_count < MAX_CLIENTS) {
        clients[client_count] = (Client*)malloc(sizeof(Client));
        clients[client_count]->id = id;
        strcpy(clients[client_count]->name, name);
        client_count++;
    }
}

// Factory Pattern
typedef struct {
    int value;
} Product;

Product* createProduct(int value) {
    Product* p = (Product*)malloc(sizeof(Product));
    p->value = value;
    return p;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A executed with value: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B executed with value: %d\n", value);
}

Strategy strategies[] = {strategyA, strategyB};

void executeStrategy(int value, int strategyIndex) {
    if (strategyIndex >= 0 && strategyIndex < 2) {
        strategies[strategyIndex](value);
    } else {
        printf("Invalid strategy index\n");
    }
}

int main() {
    srand(time(NULL));

    addClient(1, "Alice");
    addClient(2, "Bob");
    Client* client = getClient(1);
    if (client != NULL) {
        printf("Client found: %s\n", client->name);
    }

    Product* product = createProduct(rand() % 100);
    if (product != NULL) {
        printf("Product created with value: %d\n", product->value);
        free(product);
    }

    executeStrategy(rand() % 2, rand() % 2);

    for (int i = 0; i < client_count; i++) {
        free(clients[i]);
    }

    return 0;
}