#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_CLIENTS 5
typedef struct {
    int clientID[MAX_CLIENTS];
    int count;
} ClientManager;

ClientManager* getInstance() {
    static ClientManager instance;
    return &instance;
}

void addClient(int clientID) {
    ClientManager* manager = getInstance();
    if (manager->count < MAX_CLIENTS) {
        manager->clientID[manager->count++] = clientID;
    }
}

// Observer Pattern
typedef struct Observer Observer;
typedef void (*UpdateCallback)(int);

struct Observer {
    UpdateCallback update;
    Observer* next;
};

void addObserver(Observer** head, UpdateCallback callback) {
    Observer* newObserver = (Observer*)malloc(sizeof(Observer));
    newObserver->update = callback;
    newObserver->next = *head;
    *head = newObserver;
}

void notifyObservers(int clientID) {
    Observer* current = getInstance()->head;
    while (current != NULL) {
        current->update(clientID);
        current = current->next;
    }
}

void clientAddedCallback(int clientID) {
    printf("Client %d added\n", clientID);
}

int main() {
    srand(time(NULL));

    getInstance()->head = NULL;

    addObserver(&getInstance()->head, clientAddedCallback);

    for (int i = 0; i < 10; i++) {
        int clientID = rand() % 100;
        addClient(clientID);
        notifyObservers(clientID);
    }

    // Cleanup
    Observer* current = getInstance()->head;
    while (current != NULL) {
        Observer* next = current->next;
        free(current);
        current = next;
    }

    return 0;
}