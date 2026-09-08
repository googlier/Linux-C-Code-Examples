#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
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

// Observer design pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

void attach(Observer** head, Observer* newObserver) {
    if (*head == NULL) {
        *head = newObserver;
    } else {
        Observer* current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newObserver;
    }
}

void notify(Observer* head, int newData) {
    Observer* current = head;
    while (current != NULL) {
        current->update(newData);
        current = current->next;
    }
}

void updateData(Observer* observer, int newData) {
    observer->update(newData);
}

// Problem: Implement a system where a Singleton object manages data and notifies observers when the data changes
int main() {
    srand(time(NULL));
    int initialData = rand() % 100;

    Singleton* singleton = getInstance(initialData);

    Observer observer1 = { .update = updateData };
    Observer observer2 = { .update = updateData };

    attach(&singleton->instance, &observer1);
    attach(&singleton->instance, &observer2);

    int newData = rand() % 100;
    notify(singleton->instance, newData);

    return 0;
}