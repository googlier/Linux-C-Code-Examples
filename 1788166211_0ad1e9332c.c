#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

void notifyObservers(int data, Observer* head) {
    Observer* current = head;
    while (current != NULL) {
        current->update(data);
        current = current->next;
    }
}

Observer* addObserver(Observer* head, void (*update)(int)) {
    Observer* newObserver = (Observer*)malloc(sizeof(Observer));
    newObserver->update = update;
    newObserver->next = head;
    return newObserver;
}

void observer1(int data) {
    printf("Observer 1: %d\n", data);
}

void observer2(int data) {
    printf("Observer 2: %d\n");
}

int main() {
    srand(time(NULL));
    int data = rand() % 100;

    Singleton* singleton = getInstance(data);
    printf("Singleton Data: %d\n", singleton->data);

    Observer* head = addObserver(NULL, observer1);
    head = addObserver(head, observer2);

    notifyObservers(data, head);

    return 0;
}