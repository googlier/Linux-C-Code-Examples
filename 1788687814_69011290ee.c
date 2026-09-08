#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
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

// Observer Design Pattern
typedef struct Observer {
    int (*update)(struct Observer*, int);
    struct Observer* next;
} Observer;

void addObserver(Observer** head, Observer* observer) {
    observer->next = *head;
    *head = observer;
}

int notifyObservers(Observer* head, int data) {
    Observer* current = head;
    while (current != NULL) {
        current->update(current, data);
        current = current->next;
    }
    return data;
}

int updateObserver(Observer* observer, int data) {
    printf("Observer received data: %d\n", data);
    return data;
}

// Main function
int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    Observer observers[5];
    for (int i = 0; i < 5; i++) {
        observers[i].update = updateObserver;
    }

    addObserver(&observers[0].next, &observers[1]);
    addObserver(&observers[1].next, &observers[2]);
    addObserver(&observers[2].next, &observers[3]);
    addObserver(&observers[3].next, &observers[4]);

    int data = notifyObservers(observers[0].next, singleton->data);

    return 0;
}