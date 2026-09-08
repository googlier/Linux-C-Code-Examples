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
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Observer Pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(int);
} Observer;

void add_observer(Observer** head, void (*update)(int)) {
    Observer* new_observer = (Observer*)malloc(sizeof(Observer));
    new_observer->update = update;
    new_observer->next = *head;
    *head = new_observer;
}

void notify_observers(Observer* head, int data) {
    Observer* current = head;
    while (current != NULL) {
        current->update(data);
        current = current->next;
    }
}

void observer_update(int data) {
    printf("Observer received data: %d\n", data);
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    Observer* observers = NULL;
    add_observer(&observers, observer_update);
    notify_observers(observers, singleton->data);

    return 0;
}