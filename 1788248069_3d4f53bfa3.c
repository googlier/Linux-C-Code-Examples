#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

void notifyObservers(Observer* head, int data) {
    Observer* current = head;
    while (current != NULL) {
        current->update(data);
        current = current->next;
    }
}

void updateObserver(void (*func)(int), int data) {
    Observer* newObserver = (Observer*)malloc(sizeof(Observer));
    newObserver->update = func;
    newObserver->next = NULL;

    if (head == NULL) {
        head = newObserver;
    } else {
        Observer* current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newObserver;
    }
}

// Problem: Implement a program that generates a random number every second and notifies all observers about the new number
int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    Observer* head = NULL;

    void observerFunction(int data) {
        printf("New number: %d\n", data);
    }

    updateObserver(observerFunction, 0);

    for (int i = 0; i < 10; i++) {
        singleton->data = rand() % 100;
        notifyObservers(head, singleton->data);
        sleep(1);
    }

    return 0;
}