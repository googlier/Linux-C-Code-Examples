#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int* instance;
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

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

void notifyObservers(int newData) {
    Observer* temp = getInstance()->instance->next;
    while (temp != NULL) {
        temp->update(newData);
        temp = temp->next;
    }
}

void addObserver(Observer* newObserver) {
    Singleton* instance = getInstance();
    newObserver->next = instance->next;
    instance->next = newObserver;
}

void observerCallback(int newData) {
    printf("Received update: %d\n", newData);
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;

    Singleton* singletonInstance = getInstance();
    singletonInstance->data = randomValue;

    Observer observer1 = {observerCallback, NULL};
    Observer observer2 = {observerCallback, NULL};

    addObserver(&observer1);
    addObserver(&observer2);

    notifyObservers(singletonInstance->data);

    return 0;
}