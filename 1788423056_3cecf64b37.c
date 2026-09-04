#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton*
INSTANCE getSingleton() {
    static INSTANCE instance = NULL;
    if (instance == NULL) {
        instance = (INSTANCE)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

struct Singleton {
    int data;
};

// Observer Design Pattern
typedef void (*Callback)(int);

struct Observer {
    Callback cb;
    struct Observer *next;
};

void addObserver(Observer **head, Callback cb) {
    Observer *newObserver = (Observer*)malloc(sizeof(Observer));
    newObserver->cb = cb;
    newObserver->next = *head;
    *head = newObserver;
}

void notifyObservers(Observer *head, int data) {
    Observer *current = head;
    while (current != NULL) {
        current->cb(data);
        current = current->next;
    }
}

// Main Function
int main() {
    srand(time(NULL));

    Observer *observers = NULL;
    addObserver(&observers, [](int data) {
        printf("Observer 1: %d\n", data);
    });
    addObserver(&observers, [](int data) {
        printf("Observer 2: %d\n", data);
    });

    INSTANCE singleton = getSingleton();
    printf("Singleton Data: %d\n", singleton->data);

    notifyObservers(observers, singleton->data);

    Observer *current = observers;
    while (current != NULL) {
        Observer *next = current->next;
        free(current);
        current = next;
    }

    free(singleton);

    return 0;
}