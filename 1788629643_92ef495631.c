#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand() % 100;
    }
    return instance.instance;
}

// Observer Design Pattern
typedef struct Observer {
    int id;
    struct Observer *next;
    int (*update)(int);
} Observer;

void addObserver(Observer **head, int id, int (*update)(int)) {
    Observer *newObserver = malloc(sizeof(Observer));
    newObserver->id = id;
    newObserver->next = *head;
    newObserver->update = update;
    *head = newObserver;
}

int notifyObservers(Observer *head, int newValue) {
    Observer *current = head;
    while (current != NULL) {
        current->update(newValue);
        current = current->next;
    }
    return 1;
}

int updateValue(int newValue) {
    printf("Observer %d updated to %d\n", newValue, newValue);
    return 1;
}

int main() {
    srand(time(0));

    // Singleton
    Singleton *singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Observer
    Observer *observers = NULL;
    addObserver(&observers, 1, updateValue);
    addObserver(&observers, 2, updateValue);

    // Notify Observers
    notifyObservers(observers, singleton->value);

    return 0;
}