#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instances[MAX_INSTANCES];
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCES) {
        instances[instanceCount].data = value;
        instanceCount++;
        return &instances[0];
    }

    return NULL;
}

// Observer Design Pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(int value);
} Observer;

Observer* head = NULL;

void addObserver(Observer* observer) {
    observer->next = head;
    head = observer;
}

void notifyObservers(int value) {
    Observer* current = head;
    while (current != NULL) {
        current->update(value);
        current = current->next;
    }
}

// Command Design Pattern
typedef struct Command {
    void (*execute)(int value);
} Command;

void executeCommand(Command* command, int value) {
    command->execute(value);
}

// Problem: Implement a system where multiple observers can subscribe to a singleton instance and be notified when the singleton's data changes.

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance(rand() % 100);
    if (singleton == NULL) {
        printf("Failed to create singleton instance\n");
        return 1;
    }

    Observer observer1;
    observer1.update = (void (*)(int))printf("Observer 1: %d\n");
    addObserver(&observer1);

    Observer observer2;
    observer2.update = (void (*)(int))printf("Observer 2: %d\n");
    addObserver(&observer2);

    notifyObservers(singleton->data);

    singleton->data = rand() % 100;
    notifyObservers(singleton->data);

    return 0;
}