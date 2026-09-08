#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    int (*update)(int);
    struct Observer *next;
} Observer;

void addObserver(Observer* observer) {
    static Observer* head = NULL;
    if (head == NULL) {
        head = observer;
    } else {
        Observer* current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = observer;
    }
}

int notifyObservers(int newData) {
    Observer* current = getInstance()->instance->next;
    while (current != NULL) {
        current->update(newData);
        current = current->next;
    }
    return 1;
}

int updateData(int newData) {
    getInstance()->data = newData;
    return notifyObservers(newData);
}

int main() {
    srand(time(NULL));

    Observer observer1 = { .update = printf, .next = NULL };
    Observer observer2 = { .update = puts, .next = NULL };

    addObserver(&observer1);
    addObserver(&observer2);

    updateData(42);

    return 0;
}